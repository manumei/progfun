/* file : 1scramble.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* student number: S6856349 */
/* date : 06-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 1scramble.c -o 1scramble */

/* Description:
    This program checks if two strings are scramble cousins
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isScrambleEquivalent(const char *a, const char *b, int n) {
  // Returns 1 if a[0..n-1] and b[0..n-1] are scramble equivalent, 0 otherwise
  if (n == 1) {
    return a[0] == b[0];
  }
  int half = n / 2;
  return (isScrambleEquivalent(a, b, half) &&
          isScrambleEquivalent(a + half, b + half, half)) // half kept in place
         || (isScrambleEquivalent(a, b + half, half) &&
             isScrambleEquivalent(a + half, b, half)); // half swap
}

int main(int argc, char *argv[]) {
  char a[1025], b[1025];
  scanf("%1024s %1024s", a, b);
  int n = strlen(a);
  printf("%s\n", isScrambleEquivalent(a, b, n) ? "YES" : "NO");
  return 0;
}