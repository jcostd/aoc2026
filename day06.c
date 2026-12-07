#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "util.h"

/*

  --- Day 6: Obscured Airfield ---

  Visibility from the storms is so bad that you don't even notice the towering
  control tower until you're almost right next to it. Although there haven't
  been any planes in or out recently, an entire delivery of pixie dust is still
  here from one of the last planes that made it in. Since it's not a very safe
  substance to handle, the Elves shoo you away while they transfer it to the
  train.

  Because no planes are flying, the airfield staff are taking this opportunity
  to install a completely new airfield lighting system. The lighting system is a
  large, square grid of lights; each light is connected to the orthogonally (not
  diagonally) adjacent lights by wires.

  There's just one problem: the lighting system is currently all tangled up, and
  the Elves are having trouble untangling it. Fortunately, it comes with an
  instruction manual (your puzzle input) which describes which lights are
  connected to which other lights.

  For example, suppose you had the following instruction manual:

  7-8
  6-9,8
  1-4,6
  5-7,6,2
  9-2,4
  3-1
  8-3

  Each line of text contains the ID of a light, a dash, and then a
  comma-separated list of other light IDs that the first light is connected
  to. So, the line 7-8 means "light 7 is connected to light 8", while the line
  5-7,6,2 means "light 5 is connected to light 7, light 6, and light 2" (but
  says nothing about whether lights 7, 6, or 2 are connected with each
  other). Connections aren't directional; 1-2 means the same thing as 2-1.

  Visually, the above example unfolds into the following shape:

  4--9--2
  |  |  |
  1--6--5
  |  |  |
  3--8--7

  To begin, the Elves would like to know the ID of the light which is exactly in
  the middle of the grid. In the above example, the ID of the light in the
  middle of the grid is 6.

  Analyze the wire connections described in the instruction manual. What is the
  ID of the light which is exactly in the middle of the grid?

  --- Part Two ---

  Based on your analysis, the Elves start to untangle the giant grid of lights
  and wires. Directly connected lights are all the same distance apart, and the
  wires neatly form squares with lights at the corners. However, they quickly
  realize a new problem: they don't know the correct orientation for the grid!

  Fortunately, the lighting system also comes with a method that can be used to
  set up the grid in exactly the correct orientation by putting the lights with
  IDs 1, 2, and 3 at specific coordinates:

  - The light with ID 1 goes at coordinates 47,30.
  - The light with ID 2 goes at coordinates 29,59.
  - The light with ID 3 goes at coordinates 56,35.

  After flipping and rotating the grid appropriately to line up those lights at
  the necessary positions, the lighting system is correctly oriented.

  In the above example, if you were to instead place the light with ID 1 at
  11,20, place the light with ID 2 at 10,22, and place the light with ID 3 at
  12,20, then the light with ID 7 would end up at coordinates 12,22. (This
  example uses much smaller coordinates for light IDs 1, 2, and 3 because it
  unfolds into a much smaller shape than your actual input. Your actual input
  should use the three coordinates in the list above.)

  Once the lighting system is correctly positioned, what are the coordinates of
  the light with ID 2026?

*/

#define NIDS 2027

static void add_edge(IMat *adj, int *deg, int a, int b) {
	assert(a >= 0 && a < NIDS && b >= 0 && b < NIDS);
	assert(deg[a] < 4 && deg[b] < 4);
	adj->m[a][deg[a]++] = b;
	adj->m[b][deg[b]++] = a;
}

static void parse(const char *path, IMat *adj, int *deg) {
	FILE *f = fopen(path, "r");
	if (f == NULL) {
		perror(path);
		exit(1);
	}
	int a, b;
	while (fscanf(f, "%d-", &a) == 1) {
		do {
			int n = fscanf(f, "%d", &b);
			assert(n == 1);
			add_edge(adj, deg, a, b);
		} while (fgetc(f) == ',');
	}
	fclose(f);
}

static void bfs(IMat *adj, const int *deg, int start, int *dist) {
	for (int i = 0; i < NIDS; i++) dist[i] = -1;

	IQueue *q = new_iqueue(NIDS);
	dist[start] = 0;
	push_iqueue(q, start);
	while (!empty_iqueue(q)) {
		int u = pop_iqueue(q);
		for (int i = 0; i < deg[u]; i++) {
			int v = adj->m[u][i];
			if (dist[v] != -1) continue;
			dist[v] = dist[u] + 1;
			push_iqueue(q, v);
		}
	}
	free_iqueue(q);
}

/* grid_pos: coordinates of light id in a local frame where corner A is (0,0)
   and the adjacent corner B is (d,0).
   Solves distA = x + y and distB = (d - x) + y.
*/
static IPair grid_pos(const int *distA, const int *distB, int d, int id) {
	IPair p = {
		(distA[id] - distB[id] + d) / 2,
		(distA[id] + distB[id] - d) / 2
	};
	return p;
}

/* orient: apply one of the 8 rotations/reflections (t = 0..7).  Bit 4 swaps x
   and y, bit 1 negates x, bit 2 negates y.
*/
static IPair orient(IPair p, int t) {
	IPair r = p;
	if (t & 4) { r.fst = p.lst; r.lst = p.fst; }
	if (t & 1) r.fst = -r.fst;
	if (t & 2) r.lst = -r.lst;
	return r;
}

int main(int argc, char **argv) {
	assert(argc == 2);
	IMat *adj = new_imat(NIDS, 4);
	int deg[NIDS] = {0};
	parse(argv[1], adj, deg);

	/* A: any corner */
	int A = -1;
	for (int i = 0; i < NIDS && A == -1; i++) {
		if (deg[i] == 2) A = i;
	}
	assert(A >= 0);

	int distA[NIDS], distB[NIDS];
	bfs(adj, deg, A, distA);

	/* B: a corner adjacent to A (closest one) */
	int B = -1;
	for (int i = 0; i < NIDS; i++) {
		if (i != A && deg[i] == 2 && (B == -1 || distA[i] < distA[B])) B = i;
	}
	assert(B >= 0);
	bfs(adj, deg, B, distB);
	int d = distA[B];

	/* part 1: the center is d steps from both A and B */
	for (int i = 0; i < NIDS; i++) {
		if (deg[i] > 0 && distA[i] == d && distB[i] == d) {
			printf("P1: %d\n", i);
		}
	}

	/* part 2: find the orientation matching lights 1, 2, 3 */
	const IPair ref[3] = {{47, 30}, {29, 59}, {56, 35}};	/* IDs 1, 2, 3 */
	const int target = 2026;

	for (int t = 0; t < 8; t++) {
		/* translation that moves light 1 into place */
		IPair first = orient(grid_pos(distA, distB, d, 1), t);
		int dx = ref[0].fst - first.fst;
		int dy = ref[0].lst - first.lst;

		int ok = 1;
		for (int k = 1; k < 3; k++) {
			IPair r = orient(grid_pos(distA, distB, d, k + 1), t);
			if (r.fst + dx != ref[k].fst || r.lst + dy != ref[k].lst) ok = 0;
		}
		if (!ok) continue;

		IPair r = orient(grid_pos(distA, distB, d, target), t);
		printf("P2: %d,%d\n", r.fst + dx, r.lst + dy);
	}

	free_imat(adj);
	return 0;
}
