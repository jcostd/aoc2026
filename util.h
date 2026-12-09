#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>

/* careful: arguments are evaluated twice, no side effects (i++) */
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define WRAP(a,b) ((((a) % (b)) + (b)) % (b))

void *xmalloc(size_t size);
void *xcalloc(size_t n, size_t size);
void *xrealloc(void *ptr, size_t size);

/* strings */
void strsub(char *s, char *ss, int beg, int end);

/* String: growable, always '\0' terminated */
typedef struct {
	int len;		/* chars stored, '\0' excluded */
	int capacity;		/* bytes allocated */
	char *w;
} String;

String *new_string(int capacity);
void free_string(String *s);
void push_string(String *s, char c);
void concat_c_string(String *s, const char *cstr);
void print_string(const String *s);

/* qsort comparison function */
int compar_int(const void*, const void*);

/* bits */
int popcount(unsigned x);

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
void free_ivec(IVec *v);
void push_ivec(IVec *v, int elem);
int pop_ivec(IVec *v);
void set_ivec(IVec *v, int pos, int val);
int get_ivec(const IVec *v, int pos);
void qsort_ivec(IVec *v);

/* Int Matrix */
typedef struct {
	int rows;
	int cols;
	int** m;
} IMat;

IMat* new_imat(int rows, int cols);
void free_imat(IMat *m);
void print_imat(const IMat *mat);
void resize_imat(IMat *mat, int rows, int cols);
int in_imat(const IMat *mat, int row, int col);
int get_imat(const IMat *mat, int row, int col);
void set_imat(IMat *mat, int row, int col, int val);

/* Int Set: open addressing, linear probing, grows at 50% load */
typedef struct {
	int *keys;
	char *used;		/* 1 if the slot holds a key */
	int size;		/* number of keys stored */
	int capacity;		/* slots, always a power of 2 */
} ISet;

ISet *new_iset(int capacity);
void free_iset(ISet *s);
int add_iset(ISet *s, int key);	/* 1 if key was new, 0 if present */
int has_iset(const ISet *s, int key);

/* Int Queue */
typedef struct {
	IVec *v;
	int head;
} IQueue;

IQueue *new_iqueue(int capacity);
void free_iqueue(IQueue *q);
void push_iqueue(IQueue *q, int elem);
int pop_iqueue(IQueue *q);
int empty_iqueue(const IQueue *q);


#endif
