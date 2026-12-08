/* file : 3elimination.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* date : 06-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 3elimination.c -o 3elimination */

/* Description:
    find max score from the timeless and magical art of elimination
*/

#include <stdio.h>

#define MAXN 1000

int a[MAXN];           // memo cache too big for local stack, so make it global
int cache[MAXN][MAXN]; // cache[i][j] = best(i, j), or -1 if not computed yet

int best(int i, int j) {
  // max score obtainable from subarray a[i..j]

  if (i == j) {
    return a[i]; // base case, length 1 so just the number
  }

  if (cache[i][j] != -1) {
    return cache[i][j];
  }

  int len = j - i + 1;
  int takeLeft = len * a[i] + best(i + 1, j);
  int takeRight = len * a[j] + best(i, j - 1);

  // keep better option, store in cache, return
  int result = (takeLeft > takeRight) ? takeLeft : takeRight;
  cache[i][j] = result;
  return result;
}

int main(int argc, char *argv[]) {
  int n;
  scanf("%d", &n);
  for (int i = 0; i < n; i++) {
    scanf("%d", &a[i]);
  }

  // init with -1 to mean "not computed", cause 0 is a possible actual score
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cache[i][j] = -1;
    }
  }

  printf("%d\n", best(0, n - 1));
  return 0;
}