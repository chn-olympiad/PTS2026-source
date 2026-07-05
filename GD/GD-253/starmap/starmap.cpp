#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <ctime>
#include <random>
#include "starmap.h"
#define mems(x, v) memset((x), (v), sizeof (x))
#define mcpy(x, y) memcpy((x), (y), sizeof (x))
using namespace std;
typedef pair <int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef long double wisdom;

void init(int c, int t) {
	//qwq
}
const int N = 114;
bool G[N][N]; mt19937_64 rdqwq(19260817);
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v) {
	double st = clock(); vector <int> sta;
	for (int S = 0; S < (1 << n); S++) if (__builtin_popcount(S) == k) sta.push_back(S);
	
	int ans = m; vector <int> H1R0;
	while (clock() - st <= 0.2 * CLOCKS_PER_SEC) {
		int cnt = rdqwq() % (n * (n - 1) / 2 + 1);
		for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) G[i][j] = false;
		for (int i = 0; i < m; i++) G[u[i]][v[i]] = G[v[i]][u[i]] = true;
		vector <int> Ve;
		while (cnt--) {
			int S = sta[rdqwq() % sta.size()]; Ve.push_back(S);
			for (int i = 1; i <= n; i++) if (S >> (i - 1) & 1) for (int j = i + 1; j <= n; j++) if (S >> (j - 1) & 1) {
				G[i][j] ^= 1, G[j][i] ^= 1;
			}
		}
		int tot = 0; for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) tot += G[i][j];
		if (tot > ans) ans = tot, H1R0 = Ve;
	}
	report(ans);
	for (int S : H1R0) {
		vector <int> Ve; for (int i = 1; i <= n; i++) if (S >> (i - 1) & 1) Ve.push_back(i);
		invert(Ve);
	}
}
