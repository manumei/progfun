/* file : 1scramble.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* date : 06-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 1scramble.c -o 1scramble */

/* Description:
    check two strings are scramble cousins
*/

#include <stdio.h>
#include <string.h>

int scr(const char *a, const char *b, int n) {
  if (n == 1) {
    return a[0] == b[0];
  }
  int h = n / 2;
  return (scr(a, b, h) && scr(a + h, b + h, h))     // no scramble
         || (scr(a, b + h, h) && scr(a + h, b, h)); // scramble
}

int main(int argc, char *argv[]) {
  char a[1025], b[1025];
  scanf("%1024s %1024s", a, b);
  int n = strlen(a);
  printf("%s\n", scr(a, b, n) ? "YES" : "NO");
  return 0;
}