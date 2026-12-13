// mbm-publish turns madebymeat masters (lossless PNGs from gamedev/masters/ of
// github.com/mas-bandwidth/madebymeat) into the files itsmadebymeat.com
// serves, the way sovereign PRs #51 and #52 made them:
//
//   - <base>.png: the master recompressed losslessly by oxipng (-o 4
//     --strip safe), refused unless its decoded pixels equal the master's;
//   - <base>-<w>.jpg for w = 1/8, 1/4, 1/2 and all of the master's width,
//     rounded (298, 596, 1191, 2382 for a 2382 px square; 250, 500, 1000,
//     2000 for a 2000x2500 portrait): progressive JPEGs, each resized
//     from the master with Lanczos-3 and encoded by libjpeg-turbo's cjpeg
//     at quality 85, 4:4:4, optimized Huffman tables; cjpeg writes only a
//     JFIF header, so no metadata reaches them.
//
// Usage:
//
//	mbm-publish -out <dir> master.png[=base] ...   (masters in display order)
//	mbm-publish -same a.png b.png                  (pixel identity check only)
//
// It prints the sha256 of every output and, last, the cards' entries for
// the site's one data file, websites/madebymeat/pages.json, in the order
// given: paste them into their page's "cards" and write each alt.
package main

import (
	"bytes"
	"crypto/sha256"
	"flag"
	"fmt"
	"image"
	"image/draw"
	"image/png"
	"math"
	"os"
	"os/exec"
	"path/filepath"
	"strings"
)

// ladder is the JPEG widths for a master this wide; the page's script
// computes the same list (Math.round rounds halves up, as math.Round does
// for these positive values).
func ladder(w int) []int {
	return []int{int(math.Round(float64(w) / 8)), int(math.Round(float64(w) / 4)), int(math.Round(float64(w) / 2)), w}
}

func main() {
	out := flag.String("out", ".", "directory to write the site files into")
	same := flag.Bool("same", false, "only compare the decoded pixels of two PNGs")
	flag.Parse()
	if *same {
		if flag.NArg() != 2 {
			die("-same takes two PNGs")
		}
		a, b := load(flag.Arg(0)), load(flag.Arg(1))
		fmt.Printf("%s pixels sha256 %s %v\n", flag.Arg(0), pixHash(a), a.Bounds().Size())
		fmt.Printf("%s pixels sha256 %s %v\n", flag.Arg(1), pixHash(b), b.Bounds().Size())
		if n := diff(a, b); n != 0 {
			fmt.Printf("DIFFERENT: %d of %d pixels differ\n", n, a.Bounds().Dx()*a.Bounds().Dy())
			os.Exit(1)
		}
		fmt.Println("IDENTICAL")
		return
	}
	if flag.NArg() == 0 {
		die("usage: mbm-publish -out <dir> master.png[=base] ...")
	}
	for _, tool := range []string{"oxipng", "cjpeg"} {
		if _, err := exec.LookPath(tool); err != nil {
			die(tool + " not found on PATH")
		}
	}
	if err := os.MkdirAll(*out, 0o755); err != nil {
		fmt.Fprintln(os.Stderr, "mbm-publish:", err)
		os.Exit(1)
	}
	var slides []string
	for _, arg := range flag.Args() {
		path, base, _ := strings.Cut(arg, "=")
		if base == "" {
			base = strings.ReplaceAll(strings.TrimSuffix(filepath.Base(path), ".png"), "_", "-")
		}
		publish(path, base, *out)
		slides = append(slides, fmt.Sprintf("        { \"base\": %q, \"alt\": \"...\" }", base))
	}
	fmt.Println("pages.json card entries (write the alt text by hand; sizes are read from the masters):")
	fmt.Println(strings.Join(slides, ",\n"))
}

func publish(master, base, out string) (int, int) {
	src := load(master)
	size := src.Bounds().Size()
	for i := 3; i < len(src.Pix); i += 4 {
		if src.Pix[i] != 0xff {
			die(master + ": has transparent pixels; a poster master must be opaque")
		}
	}
	fmt.Printf("%s: %dx%d, pixels sha256 %s\n", master, size.X, size.Y, pixHash(src))

	pngOut := filepath.Join(out, base+".png")
	run("oxipng", "-o", "4", "--strip", "safe", "--quiet", "--force", "--out", pngOut, master)
	if n := diff(src, load(pngOut)); n != 0 {
		os.Remove(pngOut)
		die(fmt.Sprintf("%s: oxipng changed %d pixels; removed", pngOut, n))
	}
	report(pngOut)

	for _, w := range ladder(size.X) {
		h := int(math.Round(float64(size.Y) * float64(w) / float64(size.X)))
		img := src
		if w != size.X || h != size.Y {
			img = lanczos(src, w, h)
		}
		ppm := filepath.Join(out, fmt.Sprintf(".%s-%d.ppm", base, w))
		writePPM(ppm, img)
		jpg := filepath.Join(out, fmt.Sprintf("%s-%d.jpg", base, w))
		run("cjpeg", "-quality", "85", "-sample", "1x1", "-progressive", "-optimize", "-outfile", jpg, ppm)
		os.Remove(ppm)
		report(jpg)
	}
	return size.X, size.Y
}

// lanczos resizes with a separable Lanczos-3 filter, widened by the scale
// when shrinking, sampled at pixel centres and kept in float between the
// two passes; one rounding at the end.
func lanczos(src *image.NRGBA, dw, dh int) *image.NRGBA {
	sw, sh := src.Bounds().Dx(), src.Bounds().Dy()
	tmp := make([]float64, dw*sh*3)
	hw := weights(sw, dw)
	for y := 0; y < sh; y++ {
		row := src.Pix[y*src.Stride:]
		for x := 0; x < dw; x++ {
			var r, g, b float64
			for _, t := range hw[x] {
				p := row[t.i*4:]
				r += t.w * float64(p[0])
				g += t.w * float64(p[1])
				b += t.w * float64(p[2])
			}
			o := (y*dw + x) * 3
			tmp[o], tmp[o+1], tmp[o+2] = r, g, b
		}
	}
	dst := image.NewNRGBA(image.Rect(0, 0, dw, dh))
	vw := weights(sh, dh)
	for y := 0; y < dh; y++ {
		for x := 0; x < dw; x++ {
			var r, g, b float64
			for _, t := range vw[y] {
				o := (t.i*dw + x) * 3
				r += t.w * tmp[o]
				g += t.w * tmp[o+1]
				b += t.w * tmp[o+2]
			}
			p := dst.Pix[y*dst.Stride+x*4:]
			p[0], p[1], p[2], p[3] = clamp(r), clamp(g), clamp(b), 0xff
		}
	}
	return dst
}

type tap struct {
	i int
	w float64
}

func weights(in, out int) [][]tap {
	scale := float64(in) / float64(out)
	stretch := math.Max(scale, 1)
	support := 3 * stretch
	ws := make([][]tap, out)
	for o := range ws {
		centre := (float64(o) + 0.5) * scale
		lo := int(math.Floor(centre - support))
		hi := int(math.Ceil(centre + support))
		var sum float64
		for j := lo; j <= hi; j++ {
			w := lanczos3((float64(j) + 0.5 - centre) / stretch)
			if w == 0 {
				continue
			}
			i := min(max(j, 0), in-1)
			ws[o] = append(ws[o], tap{i, w})
			sum += w
		}
		for k := range ws[o] {
			ws[o][k].w /= sum
		}
	}
	return ws
}

func lanczos3(x float64) float64 {
	x = math.Abs(x)
	if x >= 3 {
		return 0
	}
	if x < 1e-9 {
		return 1
	}
	px := math.Pi * x
	return 3 * math.Sin(px) * math.Sin(px/3) / (px * px)
}

func clamp(v float64) uint8 {
	return uint8(math.Min(255, math.Max(0, math.Round(v))))
}

func load(path string) *image.NRGBA {
	f, err := os.Open(path)
	if err != nil {
		die(err.Error())
	}
	defer f.Close()
	m, err := png.Decode(f)
	if err != nil {
		die(path + ": " + err.Error())
	}
	n := image.NewNRGBA(image.Rect(0, 0, m.Bounds().Dx(), m.Bounds().Dy()))
	draw.Draw(n, n.Bounds(), m, m.Bounds().Min, draw.Src)
	return n
}

// diff counts pixels that differ; different sizes count as all of them.
func diff(a, b *image.NRGBA) int {
	if a.Bounds().Size() != b.Bounds().Size() {
		return a.Bounds().Dx() * a.Bounds().Dy()
	}
	n := 0
	for i := 0; i < len(a.Pix); i += 4 {
		if !bytes.Equal(a.Pix[i:i+4], b.Pix[i:i+4]) {
			n++
		}
	}
	return n
}

func pixHash(m *image.NRGBA) string {
	return fmt.Sprintf("%x", sha256.Sum256(m.Pix))
}

func writePPM(path string, m *image.NRGBA) {
	w, h := m.Bounds().Dx(), m.Bounds().Dy()
	buf := bytes.NewBufferString(fmt.Sprintf("P6\n%d %d\n255\n", w, h))
	for i := 0; i < len(m.Pix); i += 4 {
		buf.Write(m.Pix[i : i+3])
	}
	if err := os.WriteFile(path, buf.Bytes(), 0o600); err != nil {
		die(err.Error())
	}
}

func report(path string) {
	b, err := os.ReadFile(path)
	if err != nil {
		die(err.Error())
	}
	fmt.Printf("  %x  %9d  %s\n", sha256.Sum256(b), len(b), path)
}

func run(name string, args ...string) {
	cmd := exec.Command(name, args...)
	cmd.Stdout, cmd.Stderr = os.Stderr, os.Stderr
	if err := cmd.Run(); err != nil {
		die(fmt.Sprintf("%s: %v", name, err))
	}
}

func die(msg string) {
	fmt.Fprintln(os.Stderr, "mbm-publish:", msg)
	os.Exit(1)
}
