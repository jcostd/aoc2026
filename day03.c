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

#define MAX_ROWS 200
#define MAX_COLS 200

#define TREE 1

/* max_offset: max side of a square with top-left corner in (row, col). */
int max_offset(IMat *mat, int row, int col) {
	return MIN(mat->rows - row, mat->cols - col) - 1;
}

int find_squares_p1_aux(IMat *mat, int row, int col) {
	int count = 0;
	int max_off = max_offset(mat, row, col);
	for (int off = 1; off <= max_off; off++) {
		count += (
			mat->m[row][col + off] == TREE && /* top right */
			mat->m[row + off][col] == TREE && /* bottom left */
			mat->m[row + off][col + off] == TREE /* bottom right */
			);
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

/* find_squares_p2_aux: count squares at any rotation whose bounding box has
   top-left corner in (row, col).  Each vertex lies on a box edge, shifted by
   i clockwise (i == 0: grid-aligned), so every square is counted once.
*/
int find_squares_p2_aux(IMat *mat, int row, int col) {
	int count = 0;
	int max_off = max_offset(mat, row, col);
	for (int off = 1; off <= max_off; off++) {
		/* shift vertices clockwise by i */
		for (int i = 0; i < off; i++) {
			count += (
				mat->m[row][col+i] == TREE && /* top left */
				mat->m[row + i][col + off] == TREE && /* top right */
				mat->m[row + off - i][col] == TREE && /* bottom left */
				mat->m[row + off][col + off - i] == TREE /* bottom right */
				);
		}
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

int main(int argc, char **argv) {
	if (argc < 2) {
		fprintf(stderr, "usage: %s <file_input>\n", argv[0]);
		return 1;
	}

	FILE *f = fopen(argv[1], "r"); /* open file */
	if (f == NULL) {
		perror(argv[1]);
		return 1;
	}

	IMat *mat = new_imat(MAX_ROWS, MAX_COLS);

	int rows = 0, cols = 0;
	int i = 0, j = 0;
	int c;
	while ((c = fgetc(f)) != EOF) {
		/* go to next row */
		if (c == '\n') {
			if (j > 0) {
				cols = j;
				i++;
			}
			j = 0;
			continue;
		}

		if (i >= MAX_ROWS || j >= MAX_COLS) {
			fprintf(stderr, "input too large (max %dx%d)\n",
				MAX_ROWS, MAX_COLS);
			fclose(f);
			free_imat(mat);
			return 1;
		}

		if (c == '#') {
			mat->m[i][j] = 1;
		} else {
			mat->m[i][j] = 0;
		}
		j++;
	}
	fclose(f);			     /* close file */

	/* last line without a trailing '\n' */
	if (j > 0) {
		cols = j;
		i++;
	}

	/* resize mat with the actual size */
	rows = i;
	resize_imat(mat, rows, cols);

	printf("P1: %d\n", find_squares_p1(mat));
	printf("P2: %d\n", find_squares_p2(mat));

	free_imat(mat);
	return 0;
}
