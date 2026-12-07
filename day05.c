#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

/*

  --- Day 5: Rhythmic Factory ---

  You exit the mountain pass and turn the corner to arrive at some kind of large
  manufacturing facility. Although the facility produces a vast assortment of
  useful components, what you're here for today is multiple large tanks of magic
  smoke.

  The Elves don't need any help loading the magic smoke onto the train, so you
  spend a few minutes exploring the interesting machines in the facility. In one
  room, a group of Elves is struggling to operate what appears to be a normal
  microwave.

  As you approach, you discover that the Elves are just trying to figure out how
  to input the appropriate cook time for their lunch. Once you're close enough
  to read the button labels, you immediately realize the problem: this isn't
  actually a normal microwave at all. It's a fancy microwave.

  Fancy microwaves are similar to normal microwaves. They have a screen which
  can display digits, and they have buttons that let you input the cook
  time. However, one important difference is that fancy microwaves have unusual
  buttons (for optimized product experience ergonomics, apparently).

  The screen initially displays the value 0. The available buttons (your puzzle
  input) might be any of the following, where A and B are placeholders for
  numbers:

  - [A]: When pressed, appends A to the displayed value. (If the displayed value
  was 0, it is replaced with A instead.) So, if the screen currently shows 0,
  pushing [3] once would change the value to 3, and pushing it a second time
  would change the value to 33.


  - [*A]: When pressed, multiplies the displayed value by A. If the screen
    currently shows 0, pushing [*11] once would leave the value as 0; if the
    screen currently shows 123, pushing [*11] would change the value to 1353.

  - [/A]: When pressed, divides the displayed value by A, rounded down. If the
    screen currently shows 118, pushing [/7] would change the value to 16;
    pushing [/7] again would change the value to 2.

  - [A->B]: When pressed, replaces all instances of A in the displayed value
    with B. If the screen currently shows 101, pushing [1->8] would change the
    value to 808. If the screen currently shows 0, pushing [0->8] would change
    the value to 8.

  - [oct]: When pressed, replaces the displayed value with the digits of its
    octal representation. If the screen currently shows 123, pushing [oct] would
    change the value to 173; pushing [oct] a second time would change the value
    to 255.

  - [bksp]: When pressed, removes the rightmost digit of the displayed
    value. (If the displayed value only had one digit, the value becomes 0
    instead.) If the screen currently shows 26, pushing [bksp] would change the
    value to 2; pushing [bksp] a second time would change the value to 0, and
    pushing [bksp] again would leave the value as 0.

  Rather than call you every time they want to cook something in the microwave,
  the Elves would like to know every number that they can reach with at most
  three button presses (starting from the screen displaying 0).

  For example, suppose the fancy microwave had these buttons:

  [9] [*9] [/2] [1->9] [oct] [bksp]

  Starting from 0, you could obtain the following numbers with at most three
  button presses (where each number is followed by an example method to obtain
  it):

  000: (no buttons pushed)
  001: [9][oct][bksp]
  002: [9][/2][/2]
  004: [9][/2]
  005: [9][oct][/2]
  008: [9][*9][bksp]
  009: [9]
  011: [9][oct]
  013: [9][oct][oct]
  036: [9][/2][*9]
  040: [9][*9][/2]
  049: [9][9][/2]
  081: [9][*9]
  089: [9][*9][1->9]
  099: [9][9]
  119: [9][oct][9]
  121: [9][*9][oct]
  143: [9][9][oct]
  729: [9][*9][*9]
  819: [9][*9][9]
  891: [9][9][*9]
  999: [9][9][9]

  The sum of all of these numbers (counting each distinct number only once) is
  4268.

  Considering just the buttons on the Elves' fancy microwave, what is the sum of
  every number reachable in at most three button presses?

  --- Part Two ---

  Sometimes, when their code is compiling, the Elves have time for more than
  three button presses. They'd like to know every number they can make using the
  buttons on the fancy microwave.

  Of course, even fancy microwaves have limits, regardless of what the fancy
  salespeople want you to believe. In this case, the fancy microwave's screen
  can only display at most four digits. As a safety feature, if a button would
  cause the value displayed by the screen to exceed four digits, that button
  instead does nothing.

  So, if the displayed value were 4096, pushing [*2] would change the value to
  8192. However, pushing [*2] while the screen shows 8192 would have no effect,
  leaving the displayed value as 8192.

  Consider the above example again. Starting from 0, you could obtain many
  different numbers with any number of button presses. The sum of every distinct
  number you could obtain is 35332647.

  What is the sum of every number reachable in any number of button presses?

 */

#define MAX_BUTTONS 64
#define BUF_SIZE 1024
#define DIGITS_MAX 11		/* an int has at most 10 digits + '\0' */
/* worst case in substitute: every digit of val matches and is replaced by a
   number of DIGITS_MAX digits */
#define SUBST_BUF (DIGITS_MAX * DIGITS_MAX + 1)
#define SCREEN_MAX 9999		/* part 2: four digits */
#define PART1_DEPTH 3

typedef enum {
	BTN_INVALID,		/* parse failed */
	BTN_APPEND,		/* [A] */
	BTN_MUL,		/* [*A] */
	BTN_DIV,		/* [/A] */
	BTN_REPLACE,		/* [A->B] */
	BTN_OCT,		/* [oct] */
	BTN_BKSP		/* [bksp] */
} ButtonKind;

typedef struct {
	ButtonKind kind;
	union {
		int value;	/* for append, mul and div */
		struct {
			int from;
			int to;
		} replace;	/* for replace */
	} as;
} Button;

int append_digits(int val, int a) {
	int p = 10;

	for (int n = a; n >= 10; n /= 10) {
		p *= 10;
	}
	return val * p + a;
}

int to_oct(int n) {
	int r = 0, place = 1;

	while (n > 0) {
		r += (n % 8) * place;
		place *= 10;
		n /= 8;
	}
	return r;
}

int substitute(int val, int from, int to) {
	char src[DIGITS_MAX];
	char f[DIGITS_MAX];
	char t[DIGITS_MAX];
	char dst[SUBST_BUF];
	char *out = dst;
	const char *p = src;
	const char *m;

	snprintf(src, sizeof(src), "%d", val);
	size_t len_from = snprintf(f, sizeof(f), "%d", from);
	size_t len_to = snprintf(t, sizeof(t), "%d", to);

	while ((m = strstr(p, f))) {
		memcpy(out, p, m - p);	/* part before the match */
		out += m - p;
		memcpy(out, t, len_to);	/* replacement */
		out += len_to;
		p = m + len_from;	/* skip the match */
	}
	strcpy(out, p);		/* remaining tail */
	return (int)strtol(dst, NULL, 10);
}

Button parse_button(const char *tok) {
	Button b = {0};

	if (strcmp(tok, "[oct]") == 0) {
		b.kind = BTN_OCT;
	} else if (strcmp(tok, "[bksp]") == 0) {
		b.kind = BTN_BKSP;
	} else if (sscanf(tok, "[*%d]", &b.as.value) == 1) {
		b.kind = BTN_MUL;
	} else if (sscanf(tok, "[/%d]", &b.as.value) == 1) {
		/* division by zero would crash */
		b.kind = b.as.value != 0 ? BTN_DIV : BTN_INVALID;
	} else if (sscanf(tok, "[%d->%d]", &b.as.replace.from,
			  &b.as.replace.to) == 2) {
		b.kind = BTN_REPLACE;	/* must be tried before plain [A] */
	} else if (sscanf(tok, "[%d]", &b.as.value) == 1) {
		b.kind = BTN_APPEND;
	}
	return b;
}

void inspect_button(Button b) {
	switch (b.kind) {
	case BTN_APPEND:
		printf("[%d]\n", b.as.value);
		break;
	case BTN_MUL:
		printf("[*%d]\n", b.as.value);
		break;
	case BTN_DIV:
		printf("[/%d]\n", b.as.value);
		break;
	case BTN_REPLACE:
		printf("[%d->%d]\n", b.as.replace.from, b.as.replace.to);
		break;
	case BTN_OCT:
		printf("[oct]\n");
		break;
	case BTN_BKSP:
		printf("[bksp]\n");
		break;
	default:
		printf("[invalid]\n");
		break;
	}
}

int apply_button(Button b, int val) {
	switch (b.kind) {
	case BTN_APPEND:
		return append_digits(val, b.as.value);
	case BTN_MUL:
		return val * b.as.value;
	case BTN_DIV:
		return val / b.as.value;
	case BTN_REPLACE:
		return substitute(val, b.as.replace.from, b.as.replace.to);
	case BTN_OCT:
		return to_oct(val);
	case BTN_BKSP:
		return val / 10;
	default:
		return val;
	}
}

/* reach: BFS by levels from 0.  Stop after max_depth presses (negative means no
   limit) and ignore any value above cap (the button "does nothing").  Return
   the sum of every distinct reachable value. */
int64_t reach(const Button *btns, int nbtns, int max_depth, int cap) {
	ISet *seen = new_iset(1024);
	IVec *queue = new_ivec(1024);	/* distinct values, discovery order */
	int64_t sum = 0;
	int start = 0;			/* first value of the current level */

	push_ivec(queue, 0);
	add_iset(seen, 0);
	for (int depth = 0; max_depth < 0 || depth < max_depth; depth++) {
		int end = queue->size;	/* one past the current level */

		if (start == end) break;	/* nothing new: fixed point */
		for (int i = start; i < end; i++) {
			int val = get_ivec(queue, i);

			for (int j = 0; j < nbtns; j++) {
				int nv = apply_button(btns[j], val);

				if (nv > cap) continue;
				if (add_iset(seen, nv)) push_ivec(queue, nv);
			}
		}
		start = end;
	}
	for (int i = 0; i < queue->size; i++) {
		sum += get_ivec(queue, i);
	}
	free_ivec(queue);
	free_iset(seen);
	return sum;
}

int main(int argc, char **argv) {
	if (argc < 2) {
		fprintf(stderr, "usage: %s <input_file>\n", argv[0]);
		return 1;
	}

	FILE *f = fopen(argv[1], "r"); /* open file */
	if (f == NULL) {
		perror(argv[1]);
		return 1;
	}

	char buf[BUF_SIZE];
	if (!fgets(buf, sizeof(buf), f)) {
		fprintf(stderr, "%s: empty input\n", argv[1]);
		return 1;
	}
	fclose(f);		/* close file */
	buf[strcspn(buf, "\r\n")] = '\0';

	Button btns[MAX_BUTTONS];
	int nbtns = 0;
	for (char *s = strtok(buf, " "); s; s = strtok(NULL, " ")) {
		if (nbtns == MAX_BUTTONS) {
			fprintf(stderr, "too many buttons (max %d)\n",
				MAX_BUTTONS);
			return 1;
		}
		btns[nbtns] = parse_button(s);
		if (btns[nbtns].kind == BTN_INVALID) {
			fprintf(stderr, "bad button: %s\n", s);
			return 1;
		}
		nbtns++;
	}

	printf("P1: %" PRId64 "\n", reach(btns, nbtns, PART1_DEPTH, INT_MAX));
	printf("P2: %" PRId64 "\n", reach(btns, nbtns, -1, SCREEN_MAX));

	return 0;
}
