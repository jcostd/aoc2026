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

 */

#define PUZZLE_FILE "/home/j/code/clang/aoc2026/inputs/puzzle/03puzzle.txt"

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

int main(void) {
	int rows = 5;
	int cols = 4;

	IMat *mat = new_imat(rows, cols);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			printf("(%d,%d) -> %d\t", i, j, mat->m[i][j]);
		}
		printf("\n");
	}

	rows = 10;
	cols = 10;
	resize_imat(mat, rows, cols);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			printf("(%d,%d) -> %d\t", i, j, mat->m[i][j]);
		}
		printf("\n");
	}

	rows = 2;
	cols = 2;
	resize_imat(mat, rows, cols);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			printf("(%d,%d) -> %d\t", i, j, mat->m[i][j]);
		}
		printf("\n");
	}
	free_imat(mat);
	return 0;
}
