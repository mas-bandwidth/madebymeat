# Mentats

Read the portraits from left to right. The first three are Terence Tao. The last three are Cédric Villani. These are imagined portraits, with the captions set individually for each scene.

| Order | Scene | Master | Source | Approved composition |
| --- | --- | --- | --- | --- |
| 001 | Tao in green and gold | [You cannot trust AI](../masters/001/terence-tao.png) | [SVG](sources/001-terence-tao.svg) | [Original](approved/001-terence-tao.png) |
| 002 | Tao at the desert arch | [Flashes of intuition](../masters/002/flashes-of-intuition.png) | [SVG](sources/002-flashes-of-intuition.svg) | [Original](approved/002-flashes-of-intuition.png) |
| 003 | Tao tracing the map | [Line by line](../masters/003/line-by-line.png) | [SVG](sources/003-line-by-line.svg) | [Original](approved/003-line-by-line.png) |
| 004 | Villani at the citadel | [An invitation to laziness](../masters/004/cedric-villani.png) | [SVG](sources/004-cedric-villani.svg) | [Original](approved/004-cedric-villani.png) |
| 005 | Villani on the balcony | [Millions of theorems](../masters/005/millions-of-theorems.png) | [SVG](sources/005-millions-of-theorems.svg) | [Original](approved/005-millions-of-theorems.png) |
| 006 | Villani under the eclipse | [Running out of problems](../masters/006/running-out-of-problems.png) | [SVG](sources/006-running-out-of-problems.svg) | [Original](approved/006-running-out-of-problems.png) |

## Caption sources

The opening line is the title of [Brian Keating’s interview clip](https://www.youtube.com/watch?v=1TZyzlC1G4Y), set in sentence case. Its wording has not been confirmed against a transcript. Tao’s second caption comes from [UCLA’s 2023 Math Report, page 8](https://ww3.math.ucla.edu/wp-content/uploads/2023/11/MathReport2023-final-REV.pdf#page=8). The third is from his 2023 essay [Embracing change and resetting expectations](https://unlocked.microsoft.com/ai-anthology/terence-tao/).

The Villani captions are English translations from French. The citadel and balcony lines come from the [Marianne interview](https://www.marianne.net/societe/big-brother/cedric-villani-l-ia-c-est-une-proposition-de-paresse). The balcony line makes the reference to theorems explicit. The eclipse line is from a [Radio Classique interview quoted in Le Figaro](https://www.lefigaro.fr/actualite-france/le-mathematicien-cedric-villani-met-en-garde-les-doctorants-contre-l-usage-de-l-ia-generative-20260915).

## Re-export

Each SVG contains its own portrait and outlined lettering. The PNGs are 2382 × 2382 pixels. To render a fresh set from this directory with librsvg, run the following in a shell.

```sh
mkdir -p exports
for source in sources/*.svg; do
  rsvg-convert --unlimited -o "exports/$(basename "$source" .svg).png" "$source"
done
```
