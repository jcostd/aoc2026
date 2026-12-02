#include <stdio.h>
#include <stdlib.h>
#include "util.h"

/*

  --- Day 2: Fulminating Farmland ---

  You ride the train to its first stop: a large farm surrounded by fields. The
  Elves explain that you're not actually here for anything the farm grows;
  apparently, this farm also collects thunder from passing storms. This explains
  the surprisingly rumbly crates being loaded onto the train.

  In an attempt to distance yourself from the noise, you take a walk and explore
  some of the farm. After a few minutes, you come across some Elves tinkering
  with an interesting-looking robot.

  From a brief conversation, you learn that the robot's job is to follow a long
  series of colorful waypoints, automatically watering, fertilizing, and weeding
  as it travels. The Elves are trying to figure out how far the robot's current
  program will take it.

  The waypoints appear in a repeating pattern of six colors: red (r), orange
  (o), yellow (y), green (g), blue (b), and violet (v). The robot starts at a
  red waypoint. So, the first few waypoints look like this:

  roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv...

  The robot has a program (your puzzle input) which tells it which color of
  waypoint to go to next. The robot always goes to the very next waypoint of the
  indicated color. So, if the robot were at a red waypoint, an instruction of o
  would cause it to travel a distance of 1 (to the waypoint directly in front of
  it), while an instruction of r would cause it to travel a distance of 6 before
  it found the next red waypoint.

  For example, using ^ to mark the robot's current position, suppose the robot
  had a program of obbvb:

  roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
  ^ initial robot position

  roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
   ^ robot travels distance 1 to next orange waypoint

  roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
      ^ robot travels distance 3 to next blue waypoint

  roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
	    ^ robot travels distance 6 to next blue waypoint

  roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
	     ^ robot travels distance 1 to next violet waypoint

  roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
		  ^ robot travels distance 5 to next blue waypoint

  After these instructions, the robot has traveled a total distance of 16.

  Here are a few more examples:

  - A robot with program roygbv would travel a total distance of 11.
  - A robot with program vbgyor would travel a total distance of 30.
  - A robot with program vvvvvv would travel a total distance of 35.

  However, the robot's actual program is much longer. Starting at a red
  waypoint, what distance would the program cause the robot to travel?

  --- Part Two ---

  Unfortunately, you've confirmed the Elves' suspicions: this program simply
  won't take the robot far enough.

  The Elves would just give the robot a longer program, but some of the keys on
  their keyboard are broken, so they can't type the letters they need. The only
  thing they can do is rearrange the colors in the existing program.

  However, they do know a trick for making the robot travel long
  distances. Whenever the robot is about to move, it should always get the
  instruction that would cause it to move the furthest. So, if the robot is at
  an orange waypoint, it would be best if the robot's next instruction were o
  (for distance 6); if there aren't any o instructions left, the next-best
  instruction would be r (for distance 5), and so on.

  So, your job is to rearrange the colors in the robot's program so that each
  color causes the robot to move as far as possible. For example, suppose the
  robot had an initial program of rybryb:

  - The robot starts at a red waypoint.
  - The first instruction in the rearranged program could be r (distance 6), y
    (distance 2), or b (distance 4), so the first instruction should be r.
  - The next instruction could again be r (distance 6), y (distance 2), or b
    (distance 4), so the next instruction should be r.
  - Next, there are no more r instructions left to use; the options are y
    (distance 2) or b (distance 4). So, the next instruction should be b.
  - Now, the options are b (distance 6) or y (distance 4), so the next
    instruction should again be b.
  - Finally, the only instructions left are all y, so the last two instructions
    will both be y (distance 4, then distance 6).

    So, the program rybryb could be rearranged into rrbbyy, giving a total
    distance of 32.

    Here are a few more examples:

    - The program vrvbvg could be rearranged into rvvvbg, a total distance of 33.
    - The program groovyyoyo could be rearranged for a total distance of 55.
    - The program roygbvroygbvroygbv could be rearranged for a total distance of 103.

    Use the Elves' trick to rearrange the instructions in the program. Starting
    at a red waypoint, what distance would the rearranged program cause the
    robot to travel?

 */

#define TEST_FILE_P1A "/home/j/code/clang/aoc2026/inputs/test/02testP1A.txt"
#define TEST_FILE_P1B "/home/j/code/clang/aoc2026/inputs/test/02testP1B.txt"
#define TEST_FILE_P1C "/home/j/code/clang/aoc2026/inputs/test/02testP1C.txt"
#define TEST_FILE_P1D "/home/j/code/clang/aoc2026/inputs/test/02testP1D.txt"
#define TEST_FILE_P2A "/home/j/code/clang/aoc2026/inputs/test/02testP2A.txt"
#define TEST_FILE_P2B "/home/j/code/clang/aoc2026/inputs/test/02testP2B.txt"
#define TEST_FILE_P2C "/home/j/code/clang/aoc2026/inputs/test/02testP2C.txt"
#define TEST_FILE_P2D "/home/j/code/clang/aoc2026/inputs/test/02testP2D.txt"
#define PUZZLE_FILE "/home/j/code/clang/aoc2026/inputs/puzzle/02puzzle.txt"
#define BUF_SIZE 1024
#define WAYPOINTS 6

enum waypoint {
	R = 'r',
	O = 'o',
	Y = 'y',
	G = 'g',
	B = 'b',
	V = 'v'
};

int w2i(char c) {
	switch (c) {
	case R: return 0;
	case O: return 1;
	case Y: return 2;
	case G: return 3;
	case B: return 4;
	case V: return 5;
	default: return -1;
	}
}

char i2w(int i) {
	switch (i) {
	case 0: return R;
	case 1: return O;
	case 2: return Y;
	case 3: return G;
	case 4: return B;
	case 5: return V;
	default: return -1;
	}
}

int w2p(char c) {
	int p;
	if ((p = w2i(c)) != -1)
		return p+1;
	return -1;
}

int solve_part1(char *buf) {
	int count, new, old;
	count = 0;
	new = old = 1;
	char c;
	while ((c = *(buf++)) != '\0'){
		if (c == '\n') continue;
		new = w2p(c);
		if (new <= old) {
			count += new + (WAYPOINTS - old);
		} else {
			count += new - old;
		}
		old = new;
	}
	return count;
}

int solve_part2(char *buf) {
	int v[WAYPOINTS] = {0,0,0,0,0,0};

	/* load frequences */
	char c;
	int len = 0;
	while ((c = *(buf++)) != '\0'){
		if (c == '\n') continue;
		v[w2i(c)]++;
		len++;
	}

	/* use array as a map to create the new string */
	int curr, best;
	curr = 0;
	best = -1;
	char nbuf[len+1];
	for (int i = 0; i < len; i++) {
		while (best == -1) {
			if (v[curr] > 0) {
				v[curr]--;
				best = curr;
			} else {
				curr = WRAP((curr - 1), WAYPOINTS);
			}
		}
		nbuf[i] = i2w(best);
		best = -1;
	}
	nbuf[len] = '\0';
	printf("STR: (%s)\n", nbuf);
	return solve_part1(nbuf);
}

int main(void) {
	FILE *f = fopen(PUZZLE_FILE, "r"); /* open file */
	char buf[BUF_SIZE];
	while (fgets(buf, BUF_SIZE, f)) {}
	fclose(f);			   /* close file */

	printf("PART 1: %d\n", solve_part1(buf));
	printf("PART 2: %d\n", solve_part2(buf));
	return 0;
}
