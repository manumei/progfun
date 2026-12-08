/* file : 3elimination.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* student number: S6856349 */
/* date : 06-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 3elimination.c -o 3elimination */

/* Description:
    This program finds the maximum score from edge elimination
*/

#include <stdio.h>
#include <stdlib.h>

#define MAXN 1000

void *safeMalloc(int n) {
  void *p = malloc(n);
  if (p == NULL) {
    printf("Error: malloc(%d) failed. Out of memory?\n", n);
    exit(EXIT_FAILURE);
  }
  return p;
}

// Returns the maximum score obtainable from the subarray a[left..right].
// cache[left * n + right] holds an already computed result, or -1 if not computed yet.
int maxScore(const int a[], int cache[], int n, int left, int right) {
  if (left == right) {
    return a[left]; // base case, length 1 so just the number
  }
  if (cache[left * n + right] != -1) {
    return cache[left * n + right];
  }
  int len = right - left + 1;
  int takeLeft = len * a[left] + maxScore(a, cache, n, left + 1, right);
  int takeRight = len * a[right] + maxScore(a, cache, n, left, right - 1);

  // keep better option, store in cache, return
  int result = (takeLeft > takeRight) ? takeLeft : takeRight;
  cache[left * n + right] = result;
  return result;
}

int main(int argc, char *argv[]) {
  int n;
  int a[MAXN];
  scanf("%d", &n);
  for (int i = 0; i < n; i++) {
    scanf("%d", &a[i]);
  }

  // n x n table, too big for the stack, so allocate it on the heap
  int *cache = safeMalloc(n * n * sizeof(int));
  // init with -1 to mean "not computed", cause 0 is a possible actual score
  for (int i = 0; i < n * n; i++) {
    cache[i] = -1;
  }

  printf("%d\n", maxScore(a, cache, n, 0, n - 1));
  free(cache);
  return 0;
}