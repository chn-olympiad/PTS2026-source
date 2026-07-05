#include <bits/stdc++.h>
#include "starmap.h"
#define fst first
#define scd second
#define pb emplace_back
#define mkp make_pair
#define mems(a, x) memset((a), (x), sizeof(a))

using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;
using ldb = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

void report(int);
void invert(vector<int>);

const int maxn = 510;

int n, m, K, P, deg[maxn];
pii e[maxn * maxn];

void init(int c, int t) {}

namespace Sub1 {
	int deg[maxn], b[maxn];
	bool a[maxn][maxn];
	
	void solve() {
		mems(a, 0);
		mems(deg, 0);
		for (int i = 1; i <= m; ++i) {
			++deg[e[i].fst];
			++deg[e[i].scd];
		}
		int s = 0;
		for (int i = 1; i <= n; ++i) {
			if ((n - 1 - deg[i]) & 1) {
				s += n - 2;
			} else {
				s += n - 1;
			}
		}
		report(s >> 1);
		for (int i = 1; i <= m; ++i) {
			a[e[i].fst][e[i].scd] = a[e[i].scd][e[i].fst] = 1;
		}
		for (int i = 1; i <= n; ++i) {
			int tot = 0;
			for (int j = 1; j <= n; ++j) {
				if (i != j && !a[i][j]) {
					b[++tot] = j;
				}
			}
			for (int j = 1; j < tot; j += 2) {
				int x = b[j], y = b[j + 1];
				a[i][x] ^= 1;
				a[x][i] ^= 1;
				a[i][y] ^= 1;
				a[y][i] ^= 1;
				a[x][y] ^= 1;
				a[y][x] ^= 1;
				invert(vector<int>{i, x, y});
			}
		}
	}
}

void starmap(int _n, int _m, int _k, int _p, vector<int> _u, vector<int> _v) {
	n = _n;
	m = _m;
	K = _k;
	P = _p;
	for (int i = 0; i < m; ++i) {
		e[i + 1] = pii(_u[i], _v[i]);
	}
	if (K == 3) {
		Sub1::solve();
		return;
	}
	mems(deg, 0);
	for (int i = 1; i <= m; ++i) {
		++deg[e[i].fst];
		++deg[e[i].scd];
	}
	if (K & 1) {
		int s = 0, cnt = 0;
		for (int i = 1; i <= n; ++i) {
			if ((n - 1 - deg[i]) & 1) {
				s += n - 2;
			} else {
				s += n - 1;
				++cnt;
			}
		}
		report(s >> 1);
	} else {
		int t = K * (K - 1) / 2, ans = n * (n - 1) / 2;
		if (t % 2 == 0) {
			int s = n * (n - 1) / 2;
			if ((s - m) & 1) {
				--ans;
			}
		}
		report(ans);
	}
}

