/* file : 2prefix.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* date : 06-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 2prefix.c -o 2prefix */

/* Description:
    perform prefix operations
*/

#include <stdio.h>

int prefix_eval(void) {
  int c = getchar();

  // digit
  if (c >= '0' && c <= '9') {
    return c - '0';
  }

  // if not digit, then op with expressions x and y, recurse: x op y
  // x and y could be digits, or could be operand-expressions
  int x = prefix_eval();
  int y = prefix_eval();

  // apply op
  switch (c) {
  case '+':
    return x + y;
  case '-':
    return x - y;
  case '*':
    return x * y;
  default:
    return 0; // error case
  }
}

int main(int argc, char *argv[]) {
  // recursive function reads the input char by char
  printf("%d\n", prefix_eval());
  return 0;
}