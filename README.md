# DS
# Q4. Satellite Deforestation Grid

Data Structures and Applications (BCSPCC313) | CO1 | L4 | SDG 13: Climate Action

## (a) Triplet representation

Example 5 x 5 grid with 6 flagged cells (indices start at 0):

|     | C0 | C1 | C2 | C3 | C4 |
|-----|----|----|----|----|----|
| R0  | 0  | 1  | 0  | 0  | 1  |
| R1  | 0  | 0  | 1  | 0  | 0  |
| R2  | 1  | 0  | 0  | 0  | 0  |
| R3  | 0  | 0  | 0  | 1  | 0  |
| R4  | 0  | 1  | 0  | 0  | 0  |

Triplet table (row 0 of the table is the header: rows, columns, non-zero count):

| Index | Row | Column | Value |
|-------|-----|--------|-------|
| 0     | 5   | 5      | 6     |
| 1     | 0   | 1      | 1     |
| 2     | 0   | 4      | 1     |
| 3     | 1   | 2      | 1     |
| 4     | 2   | 0      | 1     |
| 5     | 3   | 3      | 1     |
| 6     | 4   | 1      | 1     |

## (b) Memory for the 1000 x 1000 grid (4 bytes per integer)

- Full matrix: 1000 x 1000 x 4 = **4,000,000 bytes** (4 MB)
- Flagged cells: 0.5% of 1,000,000 = 5,000
- Triplet form: (5,000 + 1 header) x 3 x 4 = **60,012 bytes** (about 60 KB)

Saving = 4,000,000 - 60,012 = **3,939,988 bytes (98.50%)**, so the triplet form is about 67 times smaller.

Triplet form saves memory only while 3(k + 1) < 1,000,000, where k is the number of flagged cells. That means up to about 33% of cells flagged.

## (c) Why the saving matters for hundreds of reserves

For 300 reserves, one image each:

| Form    | Memory   |
|---------|----------|
| Full    | 1.2 GB   |
| Triplet | ~18 MB   |

- **Hardware:** all reserves fit comfortably in an ordinary computer's memory.
- **Speed:** a scan of flagged cells reads 5,000 entries instead of 1,000,000 cells (200 times fewer).
- **Transfer:** smaller files reach forest offices faster over weak networks.
- **Climate (SDG 13):** less storage, transfer and processing can reduce energy use, and faster processing helps rangers act before more forest is cleared.

## Choice of data structure

The grid is very sparse, so an array of triplets stores only the useful cells. It is simple, compact and kept in row-major order, so a cell can be found by binary search.

Its limitation is that inserting a new flag in sorted order needs shifting. Since every flag has the value 1, storing only (row, column) would save even more, but triplet form is used here as the question asks.

## Complexity (R rows, C columns, k flagged cells)

| Operation                  | Time     | Space |
|----------------------------|----------|-------|
| Convert matrix to triplets | O(R x C) | O(k) extra |
| List all flagged cells     | O(k)     | O(1) extra |
| Find one cell (binary search, not in the code) | O(log k) | O(1) extra |
| Full matrix storage        | -        | O(R x C) |

Conversion still needs the full matrix as input. If the detection system outputs flagged coordinates directly, the full matrix never has to be built.

## (d) Map legend and colour scheme

![Map legend](legend.svg)

- Unflagged cells are light grey, so they stay in the background.
- Flagged cells are vermillion (#D55E00) with a white X and black border. The symbol and the brightness difference work even without colour, so no red-green distinction is needed.
- Cells with no data are hatched, so cloud cover is not mistaken for safe forest.
- When zoomed out, group cells into 10 x 10 blocks and shade each from light to dark by the number of flags, printing the count on tap. Any block with at least one flag keeps a black outline.
- Show the total flagged count and grid coordinates so a ranger can report a location.

## How to run

    gcc q4_deforestation.c -o q4
    ./q4
