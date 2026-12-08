/* file : 2prefix.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* student number: S6856349 */
/* date : 06-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 2prefix.c -o 2prefix */

/* Description:
    This program performs prefix operations
*/

#include <stdio.h>
#include <stdlib.h>

int prefixEval(void) {
  // Reads exactly one prefix expression from the input and returns its value
  int c = getchar();

  // digit
  if (c >= '0' && c <= '9') {
    return c - '0';
  }

  // if not digit, then op with expressions x and y, recurse: x op y
  // x and y could be digits, or could be operand-expressions
  // separate statements: for unambiguous evaluation order of eval() - eval()
  int x = prefixEval();
  int y = prefixEval();

  // apply op
  switch (c) {
    case '+':
      return x + y;
    case '-':
      return x - y;
    case '*':
      return x * y;
    default:
      return 0; // invalid operator
  }
}

int main(int argc, char *argv[]) {
  // recursive function reads the input char by char
  printf("%d\n", prefixEval());
  return 0;
}