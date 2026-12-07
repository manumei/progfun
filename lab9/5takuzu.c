/* file : 5takuzu.c */
/* author : Manuel Meiriño (m.meirino.ferro@student.rug.nl) */
/* date : 07-12-2026 */
/* compile: gcc -std=c99 -Wall -pedantic 5takuzu.c -o 5takuzu */

/* Description:
    calc the maximum takuzu sum
*/

#include <stdio.h>
// unreachable, since sum of the array can never be lower than -32mil
#define GUARD (-32000000)

int f(const int a[], int n, int i, int k, int p1, int p2) {
  /*
   * Returns the maximum sum we can still add from a[i..n-1].
   *   i  = index of the element we are deciding on now
   *   k  = how many elements were selected so far (among a[0..i-1])
   *   p1 = decision for a[i-1]  (1 = selected, 0 = skipped, -1 = doesn't exist)
   *   p2 = decision for a[i-2]  (same encoding)
   */

  if (i == n) {
    return (k == n / 2) ? 0 : GUARD; // if half selected, then no further
  }
  int best = GUARD;

  // s=0 is skip, s=1 is select (binary)
  for (int s = 0; s <= 1; s++) {
    if (p1 == s && p2 == s) { // no 3 in a row
      continue;
    }

    int newK = k + s;

    // invalid to select more than half
    if (newK > n / 2) {
      continue;
    }

    // if less elements remain than needed to reach half, then invalid
    if (n - i - 1 < n / 2 - newK) {
      continue;
    }

    // recurse, move the window by one
    int sub = f(a, n, i + 1, newK, s, p1);

    if (sub == GUARD) {
      continue;
    }

    int total = s * a[i] + sub;
    if (total > best) {
      best = total;
    }
  }

  // best of the two options, or GUARD if both were dead ends
  return best;
}

int main(int argc, char *argv[]) {
  int n;
  int a[32];
  scanf("%d", &n);

  for (int i = 0; i < n; i++) {
    scanf("%d", &a[i]);
  }

  printf("%d\n", f(a, n, 0, 0, -1, -1));
  return 0;
}