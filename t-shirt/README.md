# GDC shirt

[Download the print package](gdc-antis-print.zip) · [Print instructions](print/README.txt)

The black in the proofs is the shirt fabric. The print files use bone white and acid lime. Each SVG groups its paths by ink.

| Side | Artboard | Files |
| --- | --- | --- |
| Front | 12 × 14 inches | [PDF](print/front.pdf) · [SVG](print/front.svg) · [Transparent PNG](print/front.png) |
| Back | 10.5 × 2 inches | [PDF](print/back.pdf) · [SVG](print/back.svg) · [Transparent PNG](print/back.png) |

## Front

![ANTIS FUCK OFF](proof/front.png)

## Back

![itsmadebymeat.com with a pixel cursor](proof/back.png)

## Source

The lettering uses the alphabet from *You Wouldn’t Download an AI*. To rebuild a working copy on macOS, copy the contents of `scratch/` to an empty directory, create `print/` and `proof/` there, and run `bash src/build.sh` from that directory. The scripts use Clang, pkg-config, Cairo, FreeType, Netpbm, Potrace, Node.js, librsvg and the system Courier New Bold font.
