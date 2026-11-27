ghost function f(n: nat): int
{
  if n <= 1
  then n
  else if n % 2 == 0
    then 1 + f(n - 2)
    else f(n - 1) + f(n - 3)
}

ghost function fSum(n: nat): int
{
  if n == 0 then 0 else f(n - 1) + fSum(n - 1)
}

method problem6(n:nat) returns (a: int)
  ensures a == fSum(n)
{
  var k, x, y, z;
  a, k, x, y, z := 0, 0, 0, 1, 1;  // initialize yourself
  while k < n
    invariant 0 <= k <= n && x == f(k) && y==f(k + 1)
              && z == f(k + 2) && a == fSum(k)
  {
    k := k + 1;
    a := a + x;

    // x = f(k-1)
    // y = f(k)
    // z = f(k+1)
    match k%2 {
      case 0 =>
        // f(k)   = x
        // f(k+1) = z
        // f(k+2) = k even, so 1 + f(k)
        x, y, z := y, z, 1 + y;

      case 1 =>
        // f(k)   = x
        // f(k+1) = z
        // f(k+2) = k odd, so f(k+1)+f(k-1)
        x, y, z := y, z, z+x;
    }

  }
}