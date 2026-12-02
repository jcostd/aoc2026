#ifndef UTIL_H
#define UTIL_H

#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define WRAP(a,b) ((((a) % (b)) + (b)) % (b))

void *xmalloc(int size);
void *xrealloc(void *ptr, int size);

/* Int Pair */
typedef struct {
	int fst;
	int lst;
} IPair;

void swap_ipair(IPair *a, IPair *b);

/* Int Vector */
typedef struct {
	int size;
	int capacity;
	int *elems;
} IVec;

IVec* new_ivec(int capacity);
void push_ivec(IVec *v, int elem);
int at_ivec(IVec *v, int pos);
void free_ivec(IVec *v);
void qsort_ivec(IVec *v);

/* qsort comparison function */
int compar_int(const void*, const void*);

#endif
