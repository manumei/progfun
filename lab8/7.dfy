// basically, slope search AscDesc
predicate Asc(a: array<int>)
  reads a
{
  forall i,j:: 0<=i<j<a.Length ==> a[i] <= a[j]
}

method occursInBoth(a: array<int>, b: array<int>) returns (r : bool)
  requires Asc(a) && Asc(b)
  ensures r == (exists i,j:: 0 <=i<a.Length && 0<=j<b.Length && a[i]==b[j])
{
  var i, j := 0, 0;
  r := false;
  while i < a.Length && j < b.Length && !r
    invariant 0 <= i <= a.Length && 0 <= j <= b.Length
    invariant (r || exists p,q:: i<=p<a.Length && j<=q<b.Length && a[p]==b[q]) == (exists p,q:: 0<=p<a.Length && 0<=q<b.Length && a[p]==b[q])
    decreases a.Length - i + b.Length - j
  {
    if a[i] <= b[j] {
      r := r || (a[i] == b[j]);
      i := i + 1;
    } else {
      j := j + 1;
    }
  }
}