# Made by Meat

Cartoons and humorous posters about AI in game development, published on [itsmadebymeat.com](https://itsmadebymeat.com/).

## Layout

| Path | What's there |
| --- | --- |
| `gamedev/masters/001` … `gamedev/masters/024` | Page 1, the Made by Meat posters: one lossless master PNG per directory, and nothing else. |
| `caveman/masters/001` … `caveman/masters/008` | Page 2, the Caveman series (a caveman who invented fire, by Stella and Glenn): one master per directory. |
| `wombat/masters/001` … `wombat/masters/003` | Page 3, the Fat Wombat series (an Australian AI company's models, a parody): one master per directory. These are 1086 × 1448 portrait first cuts; high-resolution masters replace them in place, under the same names. |
| `math/masters/001` | The Math series opens with [Post-GRH Megadrop!!](math/masters/001/post-grh-megadrop.png), a 4180 × 4180 lossless PNG. |
| `sheer-will/masters/001` … `sheer-will/masters/003` | [Sheer Will](sheer-will/masters/) follows a crime boss explaining the antis to his AI. Display the three panels in order. |
| `mentats/masters/001` … `mentats/masters/006` | [Mentats](mentats/scratch/README.md) pairs three portraits of Terence Tao with three of Cédric Villani. Each master is a 2382 × 2382 lossless PNG. |
| `books/masters/001` … `books/masters/007` | [Books](books/scratch/README.md) follows one red book across seven panels, from the library to the lunar footrace. Each master is a 2382 × 2382 lossless PNG. |
| `newton/masters/001` | [Newton](newton/scratch/README.md) follows Books on a separate page. Its single landscape master is a 3573 × 2382 lossless PNG. |
| `gamedev/scratch/` | Everything else from page 1: drafts, alternate generations, sources, SVGs, prompts, ZIPs, the full [poster catalog](gamedev/scratch/README.md) and the [campaign brief](gamedev/scratch/creative-brief.md). |
| `gamedev/scratch/cut/` | Masters cut from the site (`still_think_ai_sucks.png`). |
| `caveman/scratch/` | Everything else from the Caveman series: drafts, unselected panels and the original [selection list](caveman/scratch/SELECTION.md). |
| `sheer-will/scratch/` | The [approved strip and lettered SVG sources](sheer-will/scratch/). |

## The numbers are the display order

The three-digit directory numbers are the order the images appear on itsmadebymeat.com: `001` is the first slide. The file keeps its own name inside its directory; the site's base name is that name with `_` turned into `-` (`gamedev/masters/001/ethical_game_development.png` is published as `i-create-games-the-ethical-way`).

- **Add a master:** make the next number (`git mv` or add `gamedev/masters/025/<name>.png`), one image per directory.
- **Reorder:** renumber the directories with `git mv` so the numbers stay contiguous from `001`, in one commit, then republish the site in the new order.
- **Cut one:** `git mv` it to `gamedev/scratch/cut/` and close the gap in the numbers.

Remastering steps are in [AGENTS.md](AGENTS.md).

## Publishing to itsmadebymeat.com

`tools/mbm-publish` turns masters into the files the site serves: a losslessly recompressed PNG and four progressive JPEG sizes per master. It also prints the entries for the page's card lists in the order given:

```
cd tools/mbm-publish && go run . -out /tmp/mbm-out ../../gamedev/masters/*/*.png
```

It needs `oxipng` and libjpeg-turbo's `cjpeg` on the path. Every rung is at most the master's own width: a master is never upscaled, so the 1086 px Fat Wombat masters publish as 136, 272, 543 and 1086 px JPEGs, and a higher-resolution master dropped in later only needs publishing again.

The site itself lives in `websites/madebymeat` of mas-bandwidth/sovereign. Its pages and cards are one data file there, `pages.json`: adding a card or a series is the image files this tool writes, an entry in that file, and `go run .` in `websites/madebymeat-pages` (that folder's README has the steps). Nothing in the site's code is edited for content. It is shipped with that repo's `web/run.sh --diff -e site=madebymeat`.
