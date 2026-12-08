#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>
#include <math.h>
#include "util.h"

/*
  --- Day 7: Lava Flows ---

  The Elves bring the train to a stop at the base of a large volcano. An entire
  barrel of quantum uncertainty has been buried here under the ash and volcanic
  rock for security reasons.

  For additional security reasons (and definitely not just because the Elf
  responsible for bringing the shovel forgot to bring the shovel), the Elves
  didn't bring the shovel.

  Fortunately, there is an emergency backup shovel nearby, which can be found by
  following the very convenient emergency backup shovel location instructions
  (your puzzle input) that one of the Elves keeps taped to the inside of his hat
  at all times.

  The location instructions describe a set of 2D locations, each named by a
  unique sequence of capital letters. The locations are described in the
  following ways:

  - X is at 123,456 means that location X is at coordinates 123,456.

  - Y is -2,+8 from X means that location Y's coordinates can be found by starting
    at location X and then going -2,+8 from there. (So, if X were at 123,456, then
    Y would be at 121,464.)

  - Z is between X and Y means that location Z is exactly halfway between
    locations X and Y. (So, if X were at 123,456 and Y were at 121,464, then Z
    would be at 122,460.)

  For example:

  - A is at 10606,13707
  - B is +17,-161 from A
  - C is -91,+60 from D
  - E is at 10379,13888
  - G is +0,-0 from H
  - SHOVEL is between F and C
  - F is at 9960,13817
  - D is between E and B

  You can find the SHOVEL by following the instructions as necessary:

  - SHOVEL is between F and C. F is at 9960,13817, but C is unknown.
  - C is -91,+60 from D, but the location of D is unknown.
  - D is between E (at 10379,13888) and B (unknown).
  - B is +17,-161 from A (which is at 10606,13707). So, B must be at 10623,13546.
    Now that B and E are known, D must be exactly halfway between them at 10501,13717.
  - That means C must be at 10410,13777 (-91,+60 from D).
  - Since SHOVEL is exactly halfway between F (9960,13817) and C, SHOVEL must be at 10185,13797.

  So, in this example, the SHOVEL is at 10185,13797.

  As he hands you the document from the inside of his hat, the Elf warns you to
  be careful; there are a lot of extra unrelated instructions in there for
  non-shovel things. What are the coordinates of the SHOVEL?

  --- Part Two ---

  The Elves excitedly locate the shovel under a pile of excellent metamorphic
  rocks! Unfortunately, there's another problem.

  As an even further layer of security, the Elves also don't actually know where
  the barrel of quantum uncertainty was buried.

  Fortunately, the Elf who gave you the instructions remembers one important
  detail: they buried it under a giant X.

  Check your location instructions again. What are the coordinates of the X?

 */


#define EPS 1e-9

typedef enum { AT, FROM, BETWEEN } Kind;

typedef struct Entry Entry;

typedef struct Rule {
	Kind kind;
	int x, y;
	Entry *a, *b;
	struct Rule *next;
} Rule;

struct Entry {
	char name[32];
	int id;
	Rule *rules;
};

typedef struct {
	int size;		/* number of names */
	int capacity;		/* slots, always a power of 2 */
	int nrules;		/* number of equations */
	Entry *entries;
} EntryTable;

static EntryTable *new_entrytable(int capacity) {
	assert(capacity >= 0);
	int cap = 16;

	while (cap < capacity) {
		assert(cap <= INT_MAX / 2);
		cap *= 2;
	}
	EntryTable *et = xmalloc(sizeof(*et));
	et->size = 0;
	et->nrules = 0;
	et->capacity = cap;
	et->entries = xcalloc(cap, sizeof(*(et->entries)));
	return et;
}

static void free_rules(Rule *head) {
	if (head == NULL) return;
	free_rules(head->next);
	free(head);
}

static void free_entrytable(EntryTable *et) {
	if (et == NULL) return;
	for (int i = 0; i < et->capacity; i++) {
		free_rules(et->entries[i].rules);
	}
	free(et->entries);
	free(et);
}

/* hash_str: djb2 hash. */
static uint32_t hash_str(const char *s) {
	char c;
	uint32_t h = 5381;
	while ((c = *(s++)) != '\0') {
		h = h * 33 + c;
	}
	return h;
}

/* lookup: return the entry named key, inserting it if missing. */
static Entry *lookup(EntryTable *et, const char *key) {
	assert(strlen(key) < 32);
	int mask = et->capacity - 1;
	int i = (int)(hash_str(key) & (uint32_t)mask);

	Entry *e;
	while ((e = &et->entries[i])->name[0] != '\0' &&
	       strcmp(e->name, key) != 0) {
		i = (i + 1) & mask;
	}
	if (e->name[0] != '\0') return e;

	strcpy(e->name, key);
	e->id = et->size++;
	assert(et->size <= et->capacity / 2);
	return e;
}

static void add_rule(EntryTable *et, Entry *e, Kind k, int x, int y,
		     Entry *a, Entry *b) {
	Rule *r = xmalloc(sizeof(*r));
	r->kind = k;
	r->x = x;
	r->y = y;
	r->a = a;
	r->b = b;
	r->next = e->rules;
	e->rules = r;
	et->nrules++;
}

static void parse(const char *path, EntryTable *et) {
	FILE *f = fopen(path, "r");
	if (f == NULL) {
		perror(path);
		exit(1);
	}

	char line[128];
	char name[32], a[32], b[32];
	int x, y;

	while (fgets(line, sizeof(line), f) != NULL) {
		if (sscanf(line, "%31s is at %d,%d", name, &x, &y) == 3) {
			add_rule(et, lookup(et, name), AT, x, y, NULL, NULL);
		} else if (sscanf(line, "%31s is %d,%d from %31s", name, &x, &y, a) == 4) {
			add_rule(et, lookup(et, name), FROM, x, y, lookup(et, a), NULL);
		} else if (sscanf(line, "%31s is between %31s and %31s", name, a, b) == 3) {
			add_rule(et, lookup(et, name), BETWEEN, 0, 0, lookup(et, a), lookup(et, b));
		} else {
			fprintf(stderr, "invalid line: %s", line);
			exit(1);
		}
	}
	fclose(f);
}

/* build_system: one row per rule.  Columns 0..size-1 hold the coefficients, the
  last two hold the constant terms for x and y.
 */
static double **build_system(const EntryTable *et) {
	double **m = xmalloc(et->nrules * sizeof(*m));
	int n = et->size;
	int row = 0;
	for (int i = 0; i < et->capacity; i++) {
		const Entry *e = &et->entries[i];
		for (const Rule *r = e->rules; r != NULL; r = r->next) {
			double *eq = xcalloc(n+2, sizeof(*eq));
			switch (r->kind) {
			case AT:
				eq[e->id] += 1;
				break;
			case FROM:
				eq[e->id] += 1;
				eq[r->a->id] -= 1;
				break;
			case BETWEEN:
				eq[e->id] += 2;
				eq[r->a->id] -= 1;
				eq[r->b->id] -= 1;
				break;
			}
			eq[n] = r->x;
			eq[n+1] = r->y;
			m[row++] = eq;
		}
	}
	return m;
}

/* reduce: Gauss-Jordan elimination with partial pivoting.  pivot[c] is set to
 * the row solving for column c, or -1 if c is free variable.
 */
static void reduce(double **m, int rows, int n, int *pivot) {
	int rank = 0;
	for (int c = 0; c < n; c++) {
		pivot[c] = -1;
		if (rank >= rows) continue;

		int best = rank;
		for (int i = rank + 1; i < rows; i++) {
			if (fabs(m[i][c]) > fabs(m[best][c])) best = i;
		}
		if (fabs(m[best][c]) < EPS) continue;

		double *tmp = m[best];
		m[best] = m[rank];
		m[rank] = tmp;

		double p = m[rank][c];
		for (int j = c; j < n + 2; j++) m[rank][j] /= p;

		for (int i = 0; i < rows; i++) {
			double k = m[i][c];
			if (i == rank || fabs(k) < EPS) continue;
			for (int j = c; j < n + 2; j++) {
				m[i][j] -= k * m[rank][j];
			}
		}
		pivot[c] = rank++;
	}
}

/* print_pos: a position is known only if its row has no free variables. */
static void print_pos(EntryTable *et, double **m, int n, const int *pivot, const char *name) {
	int c = lookup(et, name)->id;
	int row = c < n ? pivot[c] : -1;

	for (int j = 0; row >= 0 && j < n; j++) {
		if (j != c && fabs(m[row][j]) > EPS) {
			row = -1;
		}
	}
	if (row < 0)
		printf("%s: unsolvable\n", name);
	else
		printf("%s: %.10g,%.10g\n", name, m[row][n], m[row][n + 1]);
}

int main(int argc, char **argv) {
	assert(argc == 2);
	EntryTable *et = new_entrytable(1 << 20);
	parse(argv[1], et);

	int n = et->size;
	int rows = et->nrules;
	double **m = build_system(et);
	int *pivot = xmalloc(n * sizeof(*pivot));
	reduce(m, rows, n, pivot);

	print_pos(et, m, n, pivot, "SHOVEL");	/* part 1 */
	print_pos(et, m, n, pivot, "X");	/* part 2 */

	for (int i = 0; i < rows; i++) free(m[i]);
	free(m);
	free(pivot);
	free_entrytable(et);
	return 0;
}
