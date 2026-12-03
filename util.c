#include "util.h"
#include <stdlib.h>

void* xmalloc(int size) {
	void *ptr = malloc(size);
	if (ptr == NULL) {
		exit(1);
	}
	return ptr;
}

void* xrealloc(void *ptr, int size) {
	void *new_ptr = realloc(ptr, size);
	if (new_ptr == NULL) {
		exit(1);
	}
	return new_ptr;
}

int compar_int(const void *a, const void *b) {
	int *x = (int*)a;
	int *y = (int*)b;
	if (*x == *y) {
		return 0;
	} else if (*x > *y) {
		return 1;
	}
	return -1;
}

/* IPiar impl */
void swap_ipair(IPair *a, IPair *b) {
	IPair tmp = { .fst = a->fst, .lst = a->lst };
	a->fst = b->fst;
	a->lst = b->lst;
	b->fst = tmp.fst;
	b->lst = tmp.lst;
}

/* IVec impl */
IVec* new_ivec(int capacity) {
	IVec *v = xmalloc(sizeof(*v));
	v->size = 0;
	v->capacity = capacity;
	v->elems = xmalloc(v->capacity * sizeof(int));
	return v;
}

/* push_ivec: push elem in int_vector's tail.  If no space left, duble capacity,
   than push.
*/
void push_ivec(IVec *v, int elem) {
	if (v->size >= v->capacity) {
		v->capacity *= 2;
		v->elems = xrealloc(v->elems, v->capacity * sizeof(int));
	}
	v->elems[v->size] = elem;
	v->size += 1;
}

/* at_ivec: look for elem at position pos in v->elems.  If out of bounds return
   -1.
 */
int at_ivec(IVec *v, int pos) {
	if (pos > v->size) {
		return -1;
	}
	return v->elems[pos];
}

/* qsort_ivec: use qsort from stdlib.h to sort elems vector using compr_int
   function.
 */
void qsort_ivec(IVec *v) {
	qsort(v->elems, v->size, sizeof(int), compar_int);
}

void free_ivec(IVec *v) {
	if (v->elems != NULL) {
		free(v->elems);
		v->elems = NULL;
	}
	free(v);
}

/* IMat impl */
IMat* new_imat(int rows, int cols) {
	IMat* mat = xmalloc(sizeof(*mat));
	mat->rows = rows;
	mat->cols = cols;
	mat->m = xmalloc(rows * sizeof(*mat->m));
	for (int i = 0; i < rows; i++) {
		mat->m[i] = xmalloc(cols * sizeof(int));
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

void resize_imat(IMat* mat, int rows, int cols) {
	if (mat == NULL) return;
	if (mat->rows == rows && mat->cols == cols) return;

	int old_rows = mat->rows;
	/* cols resizing */
	if (cols != mat->cols) {
		for (int i = 0; i < old_rows; i++) {
			mat->m[i] = xrealloc(mat->m[i], cols * sizeof(int));
		}
		mat->cols = cols;
	}

	/* rows resizing */
	if (rows < old_rows) {
		for (int i = rows; i < old_rows; i++) {
			free(mat->m[i]);
		}
	}

	mat->m = xrealloc(mat->m, rows * sizeof(*mat->m));
	if (rows > old_rows) {
		for (int i = old_rows; i < rows; i++) {
			mat->m[i] = xmalloc(cols * sizeof(int));
		}
	}
	mat->rows = rows;
}
