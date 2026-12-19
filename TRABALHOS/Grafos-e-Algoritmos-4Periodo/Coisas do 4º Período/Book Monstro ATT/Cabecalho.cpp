#include <stdio.h>
#include <math.h>
#include <limits.h>
#include <algorithm> // std::swap(), std::sort(), std::stable_sort(), std::binary_search(),..
#include <iostream>  // std::cout, std::cin, std::cin.getline(), std::cin.ignore(),..
#include <utility>   // std::pair, std::make_pair(), std::swap(),..
#include <numeric>   // std::accumulate(), std::partial_sum(), std::adjacent_difference(),..
#include <stack>     // std::stack
#include <queue>     // std::queue, std::priority_queue
#include <list>      // std::list
#include <map>       // std::map, std::multimap
#include <set>       // std::set, std::multiset
#include <vector>    // std::vector
#include <string>    // std::string
#include <bitset>    // std::bitset
#include <cstdlib>   // qsort(), bsearch(), srand(), rand(), atoi(), atof(),..
#include <cstring>   // memset(), memcpy(), memmove(), strlen(), strcmp(), strcpy(),..
#include <cctype>    // tolower(), toupper(),..
#include <cstdio>    // printf(), scanf(), putchar(), getchar(), puts(), gets(),..
#include <cmath>     // sqrt(), pow(), ceil(), floor(), abs(), fabs(), exp(), log(), cos(), sin(),..
#include <ctime>     // time_t, time(),..
#include <climits>

using namespace std;

//////////////////////// Prewritten code follows. Look down for solution. //////////////////////////

#define fill(a, v) memset(a, v, sizeof(a))
#define all(a) (a).begin(), (a).end()
#define var(v, n) typeof(n) v = (n)

#define checkbit(n, b) ((n>>b)&1)
#define bit(x, i) (x&(1<<i))

#define bg begin()
#define en end()
//#define sz size()
#define ff first
#define ss second
#define mp make_pair
#define pb push_back

#define foreach(i, o) for (var(i, (o).begin()); i != (o).end(); ++i)
#define forall(i, b, n) for (int i = b; i <= (n); ++i)
#define dwnall(i, b, n) for (int i = b; i >= (n); --i)
#define fori(i, b, n) for (int i = b; i < (n); ++i)
#define dwni(i, b, n) for (int i = b; i > (n); --i)

#define digits(i) (int)((log(i)/log(10))+1)
#define dround(n) (int)floor(n+0.5)

#define amax(a, b) if ((a) > b) b = (a)
#define amin(a, b) if ((a) < b) b = (a)

#define in(a, b, c) (b <= a && a <= c)

#define isEven(n) !((n)&1)
#define isOdd(n) ((n)&1)

#define debug(x) cerr << ">> " << #x " is " << (x) << endl

typedef unsigned long long ull;
typedef unsigned int ui;
typedef long long ll;

typedef pair<int, int> ii;
typedef vector<int> vi;

const int dx[] = {1, -1, 0, 0, 1, 1, -1, -1};
const int dy[] = {0, 0, 1, -1, 1, -1, 1, -1};

const int MOD = 1e9+7;
const int INF = INT_MAX;
const double EPS = 1e-10;
const double PI = acos(-1);

/*1 - x > y
  0 - igual
 -1 - menor*/
inline int cmp(double x, double y = 0, double tol = EPS) {
    return (x <= y + tol) ? (x + tol < y) ? -1 : 0 : 1;
}
