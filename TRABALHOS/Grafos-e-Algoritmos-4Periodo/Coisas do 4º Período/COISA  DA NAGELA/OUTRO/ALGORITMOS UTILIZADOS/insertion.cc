#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

void insertion (ld* v, ll n)
{
  ll i, j;
  ld temp;

  for (i = 1; i < n; ++i)
  {
    temp = v[i];
    for (j = i - 1; j >= 0 && v[j] > temp; --j)
      v[j + 1] = v[j];
    v[j + 1] = temp;
  }
}

int main()
{
  ll n = 1000000;
  ld* v = new ld[n];

  for (ll i = 0; i < n; ++i) v[i] = i;

  insertion(v, n);

  if (is_sorted(v, v + n))
    cerr << "ok\n";
  else
    cerr << "fail\n";
  delete v;

  system("( speaker-test -t sine -f 5000 )& pid=$! ; sleep 1s ; kill -9 $pid");

  return 0;
}
