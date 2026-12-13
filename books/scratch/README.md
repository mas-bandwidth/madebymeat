# Books

Seven square panels, in reading order. The worn red book goes from the library to a family, then to the Moon. The scanner leads straight into the footrace. Newton follows on a separate page.

| Panel | Caption | Approved art | Source |
| --- | --- | --- | --- |
| [001](../masters/001/library.png) | What is the purpose of a book? | [Original](approved/001-library.png) | [Lettered SVG](sources/001-library.svg) |
| [002](../masters/002/rich-author.png) | Is it to make the author rich? | [Original](approved/002-rich-author.png) | [Lettered SVG](sources/002-rich-author.svg) |
| [003](../masters/003/next-generation.png) | Or is it to speak your words to future generations? | [Original](approved/003-next-generation.png) | [Lettered SVG](sources/003-next-generation.svg) |
| [004](../masters/004/live-on.png) | To live on in some way? | [Original](approved/004-live-on.png) | [Lettered SVG](sources/004-live-on.svg) |
| [005](../masters/005/down-the-ages.png) | Passing on knowledge down the ages, beyond the span of one small life. | [Original](approved/005-down-the-ages.png) | [Lettered SVG](sources/005-down-the-ages.svg) |
| [006](../masters/006/preservation.png) | So, is training AI on copyrighted books really a moral crime? | [Original](approved/006-preservation.png) | [Lettered SVG](sources/006-preservation.svg) |
| [007](../masters/007/progress.png) | Or is it just the natural extension of what those books were really created to do? | [Original](approved/007-progress.png) | [Lettered SVG](sources/007-progress.svg) |

## Remasters

Each master is a 2382 × 2382 lossless PNG. Each SVG contains its illustration and separate caption outlines. We used four overlapping 660 × 660 crops of each approved panel for the built-in ImageGen detail passes, registered the renders to the drawing, matched the colors and blended the overlaps. We set the original captions in Times with HarfBuzz.

To reproduce a PNG from this directory, use librsvg.

```sh
rsvg-convert --unlimited sources/001-library.svg -o library.png
```

## Detail pass prompt

High-resolution archival rescan of this precise clipped square of an existing hand-inked watercolor cartoon. Frame registration is essential. Fill a 1254×1254 square with exactly the supplied partial illustration, every cutoff at the four edges identical. Keep all shapes, faces, hands, expressions, colors, irregular black lines and ink border fragments exactly where they are. Resolve tiny pen and ink hatching, paper fibers, fine stippling and watercolor texture. No shifting, changing composition, new borders, captions, invented letters or features. No zoom out or completing cut-off objects. Only the exact reference crop.
