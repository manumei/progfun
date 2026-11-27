/* file: prob6.dfy
   author: your name
   description: 2-3rd exam 2024, problem 6
*/

ghost function f(n: nat): int
{
  if n <= 2 then 2*n else f(n-1) + 2*f(n-2) + 3*f(n-3)
}

ghost function fSum(n: nat): int
{
  if n == 0 then 0 else f(n - 1) + fSum(n-1)
}

method problem6(n:nat) returns (a: int)
  ensures a == fSum(n)
{
  var k, x, y, z;
  a, k, x, y, z := 0, 0, 0, 2, 4;  // initialize yourself

  while k < n
    invariant 0<=k<=n && x==f(k) && y==f(k+1) && z==f(k+2) && a == fSum(k)
  {
    k := k + 1;
    // a := fSum(k);
    // fSum(k) = f(k-1) + fSum(k-1)
    a := x + a;

    // z := f(k+2);
    // f(k+2) = f(k+1) + 2*f(k) + 3*f(k-1)
    z := z + 2*y + 3*x;

    // y := f(k+1);
    x,y := y,z - 2*y - 3*x;
  }
}