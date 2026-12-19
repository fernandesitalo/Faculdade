#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

void shaker (ld* v, ll n)
{
  ll bottom = 0, top = n - 1, swapped = 1, i;

  while(swapped && bottom < top)
  {
    swapped = 0;
    for(i = bottom; i < top; ++i)
      if(v[i] > v[i + 1])
      {
        swap(v[i], v[i + 1]);
        swapped = 1;
      }

    for(i = --top; i > bottom; --i)
      if(v[i] < v[i - 1])
      {
        swap(v[i], v[i - 1]);
        swapped = 1;
      }
    ++bottom;
  }
}

int main()
{
  ll n = 10000;
  ld* v = new ld[n];

  for (ll i = 0; i < n; ++i) v[i] = n - i;

  shaker(v, n);

  if (is_sorted(v, v + n))
    cerr << "ok\n";
  else
    cerr << "fail\n";
  delete v;

  // system("( speaker-test -t sine -f 5000 )& pid=$! ; sleep 1s ; kill -9 $pid");

  return 0;
}
