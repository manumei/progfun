/* file : 4bracketeer.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* date : 06-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 4bracketeer.c -o 4bracketeer */

/* Description:
    match 'em brackets
*/

#include <stdio.h>

int closerOf(int c) {
  switch (c) {
  case '(':
    return ')';
  case '[':
    return ']';
  default:
    return '}'; /* c == '{' */
  }
}

/* Returns 1 if c is an opening bracket, 0 otherwise. */
int isOpener(int c) { return c == '(' || c == '[' || c == '{'; }

int match(int expected) {
  // 'expected' is like the top of the stack where the stack holds the closing
  // brackets expected for each bracket that was open and hasnt yet been closed
  int c = getchar();

  if (isOpener(c)) {
    if (!match(closerOf(c))) {
      return 0; // malformed! stop immediately
    }

    // "PUSH" to the stack, a new group starts, recurse, waiting for its closer
    return match(expected);
  }

  // "POP" when c is a closing bracket
  // (or the newline as called from main to finish)
  return c == expected;
}

int main(int argc, char *argv[]) {
  // start with newline as that is what the end expects when the stack is empty
  if (match('\n')) {
    printf("YES\n");
  } else {
    printf("NO\n");
  }
  return 0;
}