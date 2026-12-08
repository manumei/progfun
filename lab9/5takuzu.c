/* file : 5takuzu.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* student number: S6856349 */
/* date : 07-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 5takuzu.c -o 5takuzu */

/* Description:
    This program calculates the maximum takuzu sum of an array
*/
#include <stdio.h>
#include <stdlib.h>

#define MAXN 32

// Marks a dead end (no valid selection possible). A takuzu sum selects n/2 <= 16
// values that are each >= -10^6, so a real sum is always >= -16000000.
#define IMPOSSIBLE (-32000000)

/*
 * Returns the maximum sum we can still add from a[i..n-1],
 * or IMPOSSIBLE if no valid selection can be completed from this state.
 *   i        = index of the element we are deciding on now
 *   selected = how many elements were selected so far (among a[0..i-1])
 *   prev1    = decision for a[i-1]  (1 = selected, 0 = skipped, -1 = doesn't exist)
 *   prev2    = decision for a[i-2]  (same encoding)
 */
int maxTakuzuSum(const int a[], int n, int i, int selected, int prev1, int prev2) {
  if (i == n) {
    // valid only if exactly half were selected; nothing left to add
    return (selected == n / 2) ? 0 : IMPOSSIBLE;
  }
  int best = IMPOSSIBLE;

  // choice=0 is skip, choice=1 is select (binary)
  for (int choice = 0; choice <= 1; choice++) {
    if (prev1 == choice && prev2 == choice) { // no 3 in a row
      continue;
    }

    int newSelected = selected + choice;

    // invalid to select more than half
    if (newSelected > n / 2) {
      continue;
    }

    // if less elements remain than needed to reach half, then invalid
    if (n - i - 1 < n / 2 - newSelected) {
      continue;
    }

    // recurse, move the window by one
    int restSum = maxTakuzuSum(a, n, i + 1, newSelected, choice, prev1);

    // the rest can't be completed validly, so drop this option
    if (restSum == IMPOSSIBLE) {
      continue;
    }

    int total = choice * a[i] + restSum;
    if (total > best) {
      best = total;
    }
  }

  // best of the two options, or GUARD if both were dead ends
  return best;
}

int main(int argc, char *argv[]) {
  int n;
  int a[MAXN];
  scanf("%d", &n);

  for (int i = 0; i < n; i++) {
    scanf("%d", &a[i]);
  }

  printf("%d\n", maxTakuzuSum(a, n, 0, 0, -1, -1));
  return 0;
}