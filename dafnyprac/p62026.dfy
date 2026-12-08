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
      // [func] f(k)   = 2*f(h) + k                         (k even)
      // [func] f(k+1) = 3*f((k+2)/2) + (k+1) = 3*f(h+1) + k + 1   (k+1 odd)
      // [inva] f(n) = x*f(k) + y*f(k+1) + z
      // f(n) = x*(2*f(h) + k) + y*(3*f(h+1) + k + 1) + z
      // f(n) = 2x*f(h) + 3y*f(h+1) + (z + x*k + y*(k+1))
      x, y, z := 2*x, 3*y, z + x*k + y*(k+1);
    } else {
      assert k == 2*h + 1;
      // [func] f(k)   = 3*f((k+1)/2) + k = 3*f(h+1) + k     (k odd; (k+1)/2 = h+1, rounded UP)
      // [func] f(k+1) = 2*f((k+1)/2) + (k+1) = 2*f(h+1) + k + 1   (k+1 even)
      // [inva] f(n) = x*f(k) + y*f(k+1) + z
      // f(n) = x*(3*f(h+1) + k) + y*(2*f(h+1) + k + 1) + z
      // f(n) = 0*f(h) + (3x + 2y)*f(h+1) + (z + x*k + y*(k+1))
      x, y, z := 0, 3*x + 2*y, z + x*k + y*(k+1);
    }
    k := h;
  }
  // k is 1 at the end, so f(n) = x*f(1) + y*f(2) + z = x*1 + y*4 + z
  r := x + 4*y + z;
}