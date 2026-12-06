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

  // not digit, then operand
  // recursive case: followed by 2 expressions x and y, do x op y
  // x and y could be digits, or could be operand-expressions)
  int x = prefix_eval();
  int y = prefix_eval();

  // apply op
  if (c == '+')
    return x + y;
  if (c == '-')
    return x - y;
  return x * y; // if (c == '*')
}

int main(int argc, char *argv[]) {
  // recursive function reads the input char by char
  printf("%d\n", prefix_eval());
  return 0;
}