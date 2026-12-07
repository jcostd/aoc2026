#include <stdio.h>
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

 */

#define MAX_BUTTONS 64
#define BUF_SIZE 1024

typedef enum {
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
		int value;	/* for append and mul */
		struct {
			int from;
			int to;
		} replace;	/* for replace */
	} as;
} Button;

Button parse_button(const char *tok) {
	char *s = tok;
	s++;			/* skip [ */
	char c;
	Button b = {0};
	while ((c = *(s++)) != ']') {
		if (c == '*' || c == '/') {
			/* TODO */
		}
	}

	return b;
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

	Button btns[MAX_BUTTONS];
	int nbtns = 0;
	char buf[BUF_SIZE];
	while (fgets(buf, BUF_SIZE, f)) {
		buf[strcspn(buf, "\n")] = '\0';	/* strip newline */
		if (buf[0] == '\0') continue;	/* skip empty lines */
	}
	fclose(f);		/* close file */

	char *s = strtok(buf, " ");
	printf("%s\n", s);
	while ((s = strtok(NULL, " "))) {
			printf("%s\n", s);
	}

	return 0;
}
