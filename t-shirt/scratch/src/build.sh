set -eu
clang++ -O3 -std=c++17 src/draw.cpp -o src/draw $(pkg-config --cflags --libs cairo cairo-ft freetype2)
./src/draw
for f in src/*-{lime,bone}.png;do
 pngtopnm "$f" | potrace -s -t 9 -a 0.82 -O 0.33 -o "${f%.png}.svg"
done

node src/export.cjs
node src/resolution.cjs
