#include "starmap.h"
#include <cstdio>
#include <algorithm>
typedef long long ll;
const int N = 505;
int test_case, T;
void init(int c, int t) {
	test_case = c, T = t;
}
int mp[N][N];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= n; j++)
			mp[i][j] = 0;
	for (int i = 0; i < m; i++)
		mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1;
	report(n * (n - 1) >> 1);
}
/*
LHSX - KaoShengMiHuoXingWeiDaShang:
Day2: @ 2026/3/8
- 8:35
Woah, what a miracle, p >= n(n-1)/2.
Why there's no particial score with k = 2.
Maybe the only thing we can do is case 1-4.
Oh, stardust, stardust..
- 10:06
Just find that the function name is "invert",
maybe a little tip for you?
- 10:39
Oh come on, I can't think any way to solve this.
The modify way is really, really mysterious.
*/