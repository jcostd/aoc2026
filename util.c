#include "util.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void strsub(char *s, char *ss, int beg, int end) {
	int i = 0;
	while (i < end) {
		ss[i] = s[beg + i];
		i++;
	}
	ss[i] = '\0';
}

String *new_string(size_t len) {
	assert(len >= 0);
	String *s = xmalloc(sizeof(*s));
	s->len = len;
	s->w = xmalloc(len * sizeof(char));
	return s;
}

void free_string(String *s) {
	if (s == NULL) return;
	free(s->w);
	free(s);
}

void concat_c_string(String *s, char *cstr) {
	int clen = strlen(cstr);
	int k = (int)s->len;
	s->w = xrealloc(s->w, (s->len + clen) * sizeof(char));
	for (int i = 0; i < clen; i++) {
		s->w[k++] = cstr[i];
	}
	s->len += clen;
}

void resize_string(String *s, size_t len) {
	assert(len > 0);
	s->w = xrealloc(s->w, len);
	s->len = len;
}

void print_string(String *s) {
	for (int i = 0; i < (int)s->len; i++) {
		printf("%c", s->w[i]);
	}
	printf("\n");
}

int compar_int(const void *a, const void *b) {
	int x = *(const int *)a;
	int y = *(const int *)b;
	return (x > y) - (x < y);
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
