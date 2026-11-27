ghost function f(n : int): int
{
  if n < 2 then n
  else if n%2 == 0
  then 2*f(n/2) + n
  else 3*f((n+1)/2) + n
}

method problem6(n: int) returns (r: int)
  requires n > 0
  ensures r == f(n)
{
  var k := n;
  var x, y, z := 1,0,0;
  while k > 1
    invariant 1 <= k <= n && f(n) == x*f(k) + y*f(k+1) + z
  {
    var h := k/2;
    if k%2 == 0 {
      assert k == 2*h;
      x, y, z := 2*x, 3*y, x*k + y*(k+1) + z;
    } else {
      assert k == 2*h + 1;
      x, y, z := 0, 3*x + 2*y, x*k + y*(k+1) + z;
    }
    k := h;
  }
  // k is 1 at the end, so f(n) = x*f(1) + y*f(2) + z = x*1 + y*4 + z
  r := x + 4*y + z;
}