#include <stdio.h>
#include "util.h"

/*

  --- Day 3: Foggy Forest ---

  The train comes to a stop in a large, misty forest. The Elves are here for
  petrichor, and they need the highest quality petrichor possible. The best
  petrichor comes from natural forests, but the Elves are having trouble
  remembering whether this part of the forest is natural or artificial.

  The local afforestation protocols call for trees in artificial forests to be
  somewhat evenly spaced, causing them to sometimes appear in predictable
  arrangements. Even if the forest has been left unattended for a while, these
  predictable arrangements can sometimes still be detected.

  That's where you come in. The Elves hand you a map of all of the trees in the
  area (your puzzle input).

  The map is a grid where each position either contains a tree (#) or just
  ground (.). Your job is to count the number of times that four trees occur
  exactly at the four corners of a grid-aligned square.

  For example, each of these small maps contains one square:

  #...#
  .....
  .....
  .....
  #...#

  .#..#
  .....
  .....
  .#..#
  .....

  .....
  .....
  .##..
  .##..
  .....

  #.###
  .##.#
  ##.##
  .#.#.
  .##.#

  These maps each contain two squares:

  #..#
  .##.
  .##.
  #..#

  #...#
  .....
  ..#.#
  .....
  #.#.#

  #...#..
  .......
  ..#...#
  .......
  #...#..
  .......
  ..#...#

  .##..
  .##.#
  .....
  #.##.
  ..##.

  This map contains 5 squares (four small and one large):

  #.#.#
  .....
  #.#.#
  .....
  #.#.#

  This map contains 30 squares:

  #####
  #####
  #####
  #####
  #####

  Analyze your map of all the trees in the area. How many squares does the map
  contain?

  --- Part Two ---

  As you're finishing your analysis, one of the Elves points out that the local
  afforestation protocols don't actually require that the trees be planted in a
  grid-aligned way. The resulting squares might be rotated!

  Your job is once again to count squares, but now, you'll need to include
  squares at any rotation. For example, these maps each contain one square:

  #...#
  .....
  .....
  .....
  #...#

  .#...
  ....#
  .....
  #....
  ...#.

  ..#..
  .....
  #...#
  .....
  ..#..

  ....#..
  .......
  #......
  .......
  ......#
  .......
  ..#....

  These maps each contain 6 squares (four small squares, a medium square, and a
  large square):

  #..#..#
  .......
  .......
  #..#..#
  .......
  .......
  #..#..#

  ..#....
  ....#..
  .#....#
  ...#...
  #....#.
  ..#....
  ....#..

  This map contains 5 squares:

  #.###
  .##.#
  ##.##
  .#.#.
  .##.#

  This map contains 196 squares:

  #######
  #######
  #######
  #######
  #######
  #######
  #######

  Analyze your map again. Allowing for rotated squares, how many squares does
  the map contain?

 */

#define PUZZLE_FILE "/home/j/code/clang/aoc2026/inputs/puzzle/03puzzle.txt"

/* TEST P1 */
/* contains 1 square */
#define TEST_FILE_P1A "/home/j/code/clang/aoc2026/inputs/test/03testP1A.txt"
#define TEST_FILE_P1B "/home/j/code/clang/aoc2026/inputs/test/03testP1B.txt"
#define TEST_FILE_P1C "/home/j/code/clang/aoc2026/inputs/test/03testP1C.txt"
#define TEST_FILE_P1D "/home/j/code/clang/aoc2026/inputs/test/03testP1D.txt"

/* contains 2 squares */
#define TEST_FILE_P1E "/home/j/code/clang/aoc2026/inputs/test/03testP1E.txt"
#define TEST_FILE_P1F "/home/j/code/clang/aoc2026/inputs/test/03testP1F.txt"
#define TEST_FILE_P1G "/home/j/code/clang/aoc2026/inputs/test/03testP1G.txt"
#define TEST_FILE_P1H "/home/j/code/clang/aoc2026/inputs/test/03testP1H.txt"

/* contains 5 squares */
#define TEST_FILE_P1I "/home/j/code/clang/aoc2026/inputs/test/03testP1I.txt"

/* contains 30 squares */
#define TEST_FILE_P1L "/home/j/code/clang/aoc2026/inputs/test/03testP1L.txt"

/* TEST P2 */
/* contains 1 square */
#define TEST_FILE_P2A "/home/j/code/clang/aoc2026/inputs/test/03testP2A.txt"
#define TEST_FILE_P2B "/home/j/code/clang/aoc2026/inputs/test/03testP2B.txt"
#define TEST_FILE_P2C "/home/j/code/clang/aoc2026/inputs/test/03testP2C.txt"
#define TEST_FILE_P2D "/home/j/code/clang/aoc2026/inputs/test/03testP2D.txt"

/* contains 6 sqaures */
#define TEST_FILE_P2E "/home/j/code/clang/aoc2026/inputs/test/03testP2E.txt"
#define TEST_FILE_P2F "/home/j/code/clang/aoc2026/inputs/test/03testP2F.txt"

/* contains 5 squares */
#define TEST_FILE_P2G "/home/j/code/clang/aoc2026/inputs/test/03testP2G.txt"

/* contains 196 squares */
#define TEST_FILE_P2H "/home/j/code/clang/aoc2026/inputs/test/03testP2H.txt"

#define MAX_ROWS 200
#define MAX_COLS 200

#define TREE 1

int is_inside_mat(IMat *mat, int row, int col) {
	if (row >= mat->rows || col >= mat->cols) {
		return 0;
	}
	return 1;
}

/* Part 1 */
int find_squares_p1_aux(IMat *mat, int row, int col) {
	int off = 1;
	int count = 0;
	while (is_inside_mat(mat, row + off, col + off)) {
		count += (
			mat->m[row][col + off] == TREE && /* right */
			mat->m[row + off][col] == TREE && /* bottom left */
			mat->m[row + off][col + off] == TREE /* bottom right */
			);
		off++;
	}
	return count;
}


int find_squares_p1(IMat *mat) {
	int count = 0;
	for (int i = 0; i < mat->rows; i++) {
		for (int j = 0; j < mat->cols; j++) {
			if (mat->m[i][j] == 0) continue;
			count += find_squares_p1_aux(mat, i, j);
		}
	}
	return count;
}

/* Part 2 */
int find_squares_p2_aux(IMat *mat, int row, int col) {
	int off = 1;
	int count = 0;
	while (is_inside_mat(mat, row + off, col + off)) {
		/* rotate */
		for (int i = 0; i < off; i++) {
			count += (
				mat->m[row][col+i] == TREE && /* top left */
				mat->m[row + i][col + off] == TREE && /* top right */
				mat->m[row + off - i][col] == TREE && /* bottom left */
				mat->m[row + off][col + off - i] == TREE /* bottom right */
				);
		}
		off++;
	}
	return count;
}

int find_squares_p2(IMat *mat) {
	int count = 0;
	for (int i = 0; i < mat->rows; i++) {
		for (int j = 0; j < mat->cols; j++) {
			count += find_squares_p2_aux(mat, i, j);
		}
	}
	return count;
}

int main(void) {
	IMat *mat = new_imat(MAX_ROWS, MAX_COLS);

	int rows, cols;
	int i, j;
	i = j = 0;
	char c;
	FILE *f = fopen(PUZZLE_FILE, "r"); /* open file */
	while ((c = fgetc(f)) != EOF) {
		/* go to next row */
		if (c == '\n') {
			cols = j;
			j = 0;
			i++;
			continue;
		}

		if (c == '#') {
			mat->m[i][j] = 1;
		} else {
			mat->m[i][j] = 0;
		}
		j++;
	}
	fclose(f);			     /* close file */

	/* resize mat with the actual size */
	rows = i;
	resize_imat(mat, rows, cols);

	printf("P1: %d\n", find_squares_p1(mat));
	printf("P2: %d\n", find_squares_p2(mat));

	free_imat(mat);
	return 0;
}
