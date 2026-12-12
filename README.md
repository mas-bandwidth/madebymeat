# Made by Meat

Cartoons and humorous posters about AI in game development, published on [itsmadebymeat.com](https://itsmadebymeat.com/).

## Layout

| Path | What's there |
| --- | --- |
| `masters/001` … `masters/024` | Page 1, the Made by Meat posters: one lossless master PNG per directory, and nothing else. |
| `caveman/masters/001` … `caveman/masters/008` | Page 2, the Caveman series (a caveman who invented fire, by Stella and Glenn): one master per directory. |
| `scratch/` | Everything else from page 1: drafts, alternate generations, sources, SVGs, prompts, ZIPs, the full [poster catalog](scratch/README.md) and the [campaign brief](scratch/creative-brief.md). |
| `scratch/cut/` | Masters cut from the site (`still_think_ai_sucks.png`). |
| `caveman/scratch/` | Everything else from the Caveman series: drafts, unselected panels and the original [selection list](caveman/scratch/SELECTION.md). |

## The numbers are the display order

The three-digit directory numbers are the order the images appear on itsmadebymeat.com: `001` is the first slide. The file keeps its own name inside its directory; the site's base name is that name with `_` turned into `-` (`masters/001/ethical_game_development.png` is published as `i-create-games-the-ethical-way`).

- **Add a master:** make the next number (`git mv` or add `masters/025/<name>.png`), one image per directory.
- **Reorder:** renumber the directories with `git mv` so the numbers stay contiguous from `001`, in one commit, then republish the site in the new order.
- **Cut one:** `git mv` it to `scratch/cut/` and close the gap in the numbers.

Remastering steps are in [AGENTS.md](AGENTS.md).

## Publishing to itsmadebymeat.com

`tools/mbm-publish` turns masters into the files the site serves: a losslessly recompressed PNG and four progressive JPEG sizes per master. It also prints the entries for the page's card lists in the order given:

```
cd tools/mbm-publish && go run . -out /tmp/mbm-out ../../masters/*/*.png
```

It needs `oxipng` and libjpeg-turbo's `cjpeg` on the path. The site itself lives in `websites/madebymeat` of mas-bandwidth/sovereign, and is shipped with that repo's `web/run.sh --diff -e site=madebymeat`.
