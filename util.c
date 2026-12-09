#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "util.h"

void *xmalloc(size_t size) {
	void *ptr = malloc(size);
	if (ptr == NULL && size > 0) {
		perror("malloc");
		exit(1);
	}
	return ptr;
}

void *xcalloc(size_t n, size_t size) {
	void *ptr = calloc(n, size);
	if (ptr == NULL && n > 0 && size > 0) {
		perror("calloc");
		exit(1);
	}
	return ptr;
}

void *xrealloc(void *ptr, size_t size) {
	if (size == 0) {
		free(ptr);
		return NULL;
	}
	void *new_ptr = realloc(ptr, size);
	if (new_ptr == NULL) {
		perror("realloc");
		exit(1);
	}
	return new_ptr;
}

int compar_int(const void *a, const void *b) {
	int x = *(const int *)a;
	int y = *(const int *)b;
	return (x > y) - (x < y);
}

/* popcount: number of set bits in x (Kernighan) */
int popcount(unsigned x) {
	int n = 0;

	for (; x; n++) {
		x &= x - 1;
	}
	return n;
}

void strsub(char *s, char *ss, int beg, int end) {
	int i = 0;
	while (i < end) {
		ss[i] = s[beg + i];
		i++;
	}
	ss[i] = '\0';
}

/* String impl: w is always '\0' terminated, len does not count the '\0'. */

/* reserve_string: make room for extra chars plus the terminating '\0'. */
static void reserve_string(String *s, int extra) {
	assert(extra >= 0 && extra < INT_MAX - s->len);
	int need = s->len + extra + 1;

	if (need <= s->capacity) return;
	while (s->capacity < need) {
		assert(s->capacity <= INT_MAX / 2);
		s->capacity *= 2;
	}
	s->w = xrealloc(s->w, s->capacity);
}

/* new_string: return an empty string.  capacity is rounded up to a power of 2
   (minimum 16).
*/
String *new_string(int capacity) {
	assert(capacity >= 0);
	int cap = 16;

	while (cap < capacity) {
		assert(cap <= INT_MAX / 2);
		cap *= 2;
	}
	String *s = xmalloc(sizeof(*s));
	s->len = 0;
	s->capacity = cap;
	s->w = xmalloc(cap);
	s->w[0] = '\0';
	return s;
}

void free_string(String *s) {
	if (s == NULL) return;
	free(s->w);
	free(s);
}

/* push_string: append c to the end of s. */
void push_string(String *s, char c) {
	reserve_string(s, 1);
	s->w[s->len++] = c;
	s->w[s->len] = '\0';
}

/* concat_c_string: append cstr to s.  cstr must not point inside s->w. */
void concat_c_string(String *s, const char *cstr) {
	int clen = (int)strlen(cstr);

	reserve_string(s, clen);
	memcpy(s->w + s->len, cstr, clen + 1);	/* copy the '\0' too */
	s->len += clen;
}

void print_string(const String *s) {
	printf("%s\n", s->w);
}

/* IPair impl */
void swap_ipair(IPair *a, IPair *b) {
	IPair tmp = *a;
	*a = *b;
	*b = tmp;
}

/* IVec impl */
IVec* new_ivec(int capacity) {
	assert(capacity >= 0);
	IVec *v = xmalloc(sizeof(*v));
	v->size = 0;
	v->capacity = capacity;
	v->elems = xmalloc(v->capacity * sizeof(int));
	return v;
}

/* push_ivec: push elem in int_vector's tail.  If no space left, double
   capacity, then push.
*/
void push_ivec(IVec *v, int elem) {
	if (v->size >= v->capacity) {
		v->capacity = v->capacity > 0 ? v->capacity * 2 : 8;
		v->elems = xrealloc(v->elems, v->capacity * sizeof(int));
	}
	v->elems[v->size] = elem;
	v->size += 1;
}

int pop_ivec(IVec *v) {
	assert(v->size > 0);
	v->size--;
	return v->elems[v->size];
}

/* get_ivec: return elem at position pos in v->elems.  Abort if pos is out of
   bounds.
*/
int get_ivec(const IVec *v, int pos) {
	assert(pos >= 0 && pos < v->size);
	return v->elems[pos];
}

/* set_ivec: update value at position pos in v->elems.  Abort if pos is out of
 * bounds. */
void set_ivec(IVec *v, int pos, int val) {
	assert(pos >= 0 && pos < v->size);
	v->elems[pos] = val;
}

/* qsort_ivec: use qsort from stdlib.h to sort elems vector using compar_int
   function.
 */
void qsort_ivec(IVec *v) {
	qsort(v->elems, v->size, sizeof(int), compar_int);
}

void free_ivec(IVec *v) {
	if (v == NULL) return;
	free(v->elems);
	free(v);
}

/* IMat impl */
IMat* new_imat(int rows, int cols) {
	IMat* mat = xmalloc(sizeof(*mat));
	mat->rows = rows;
	mat->cols = cols;
	mat->m = xmalloc(rows * sizeof(*mat->m));
	for (int i = 0; i < rows; i++) {
		mat->m[i] = xcalloc(cols, sizeof(int));
	}
	return mat;
}

void free_imat(IMat *mat) {
	if (mat == NULL) return;
	for (int i = 0; i < mat->rows; i++) {
		free(mat->m[i]);
	}
	free(mat->m);
	free(mat);
}

void print_imat(const IMat *mat) {
	for (int i = 0; i < mat->rows; i++) {
		for (int j = 0; j < mat->cols; j++) {
			printf("%4d ", mat->m[i][j]);
		}
		printf("\n");
	}
}

int in_imat(const IMat *mat, int row, int col) {
	return row >= 0 && row < mat->rows && col >= 0 && col < mat->cols;
}

/* get_imat: return elem at position row,col in mat->m.  Abort if row or col is
   out of bounds. */
int get_imat(const IMat *mat, int row, int col) {
	assert(in_imat(mat, row, col));
	return mat->m[row][col];
}

/* set_imat: update value at position row,col in mat->m.  Abort if row or col is
 * out of bounds. */
void set_imat(IMat *mat, int row, int col, int val) {
	assert(in_imat(mat, row, col));
	mat->m[row][col] = val;
}

/* resize_imat: resize mat to rows x cols.  Existing elems are kept, new ones
   are set to 0.
*/
void resize_imat(IMat *mat, int rows, int cols) {
	assert(rows >= 0 && cols >= 0);
	if (mat == NULL) return;
	if (mat->rows == rows && mat->cols == cols) return;

	/* drop extra rows first */
	for (int i = rows; i < mat->rows; i++) {
		free(mat->m[i]);
	}
	int kept = MIN(rows, mat->rows);
	mat->m = xrealloc(mat->m, rows * sizeof(*mat->m));

	/* resize kept rows, zeroing new cols */
	if (cols != mat->cols) {
		for (int i = 0; i < kept; i++) {
			mat->m[i] = xrealloc(mat->m[i], cols * sizeof(int));
			if (cols > mat->cols) {
				memset(mat->m[i] + mat->cols, 0,
				       (cols - mat->cols) * sizeof(int));
			}
		}
	}

	/* add new rows */
	for (int i = kept; i < rows; i++) {
		mat->m[i] = xcalloc(cols, sizeof(int));
	}

	mat->rows = rows;
	mat->cols = cols;
}

/* ISet impl */
/* hash_int: 32-bit mixer, so that consecutive keys don't form clusters. */
static uint32_t hash_int(int k) {
	uint32_t x = (uint32_t)k;

	x ^= x >> 16;
	x *= 0x7feb352dU;
	x ^= x >> 15;
	x *= 0x846ca68bU;
	x ^= x >> 16;
	return x;
}

/* new_iset: capacity is rounded up to a power of 2 (minimum 16).  Since the
   table grows at 50% load, pass about twice the expected number of keys to
   avoid rehashing. */
ISet *new_iset(int capacity) {
	assert(capacity >= 0);
	int cap = 16;

	while (cap < capacity) {
		assert(cap <= INT_MAX / 2);
		cap *= 2;
	}
	ISet *s = xmalloc(sizeof(*s));
	s->size = 0;
	s->capacity = cap;
	s->keys = xmalloc(cap * sizeof(int));
	s->used = xcalloc(cap, sizeof(char));
	return s;
}

/* probe: return the slot holding key, or the empty slot where it belongs. */
static int probe(const ISet *s, int key) {
	int mask = s->capacity - 1;
	int i = (int)(hash_int(key) & (uint32_t)mask);

	while (s->used[i] && s->keys[i] != key) {
		i = (i + 1) & mask;
	}
	return i;
}

static void grow_iset(ISet *s) {
	int old_cap = s->capacity;
	int *old_keys = s->keys;
	char *old_used = s->used;

	assert(old_cap <= INT_MAX / 2);
	s->capacity = old_cap * 2;
	s->keys = xmalloc(s->capacity * sizeof(int));
	s->used = xcalloc(s->capacity, sizeof(char));
	for (int i = 0; i < old_cap; i++) {
		if (!old_used[i]) continue;
		int j = probe(s, old_keys[i]);
		s->keys[j] = old_keys[i];
		s->used[j] = 1;
	}
	free(old_keys);
	free(old_used);
}

/* add_iset: insert key.  Return 1 if it was new, 0 if already present. */
int add_iset(ISet *s, int key) {
	int i = probe(s, key);

	if (s->used[i]) return 0;
	if (s->size >= s->capacity / 2) {
		grow_iset(s);
		i = probe(s, key);	/* slot changed after rehash */
	}
	s->keys[i] = key;
	s->used[i] = 1;
	s->size++;
	return 1;
}

int has_iset(const ISet *s, int key) {
	return s->used[probe(s, key)];
}

void free_iset(ISet *s) {
	if (s == NULL) return;
	free(s->keys);
	free(s->used);
	free(s);
}

/* IQueue impl */
IQueue *new_iqueue(int capacity) {
	IQueue *q = xmalloc(sizeof(*q));
	q->v = new_ivec(capacity);
	q->head = 0;
	return q;
}

void free_iqueue(IQueue *q) {
	if (q == NULL) return;
	free_ivec(q->v);
	free(q);
}

void push_iqueue(IQueue *q, int elem) {
	push_ivec(q->v, elem);
}

int pop_iqueue(IQueue *q) {
	return get_ivec(q->v, q->head++);
}

int empty_iqueue(const IQueue *q) {
	return q->head >= q->v->size;
}
