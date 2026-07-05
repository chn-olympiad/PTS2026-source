#include <bits/stdc++.h>
#include "starmap.h"
#define REP(i, l, r) for (int i = (l); i <= (r); i ++)
#define DEP(i, r, l) for (int i = (r); i >= (l); i --)
#define CUP(i, l, r) for (int i = (l); i < (r); i ++)
#define fi first
#define se second
#define pb emplace_back
#define mems(a, v) memset((a), (v), sizeof(a))
#define memc(a, b) memset((a), (b), sizeof(b))
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) (int)((x).size())
using namespace std;

void init(int c, int t) {}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	vector<vector<int>> o, g(n + 1, vector<int>(n + 1, 1));
	vector<int> d(n + 1, (n - 1) & 1);
	int s = n * (n - 1) / 2, t = k * (k - 1) / 2, w = 0;

	auto rev = [&](int x, int y) {
		d[x] ^= 1, d[y] ^= 1;
		g[x][y] ^= 1, g[y][x] ^= 1;
	};

	CUP(i, 0, m) rev(u[i], v[i]);
	m = s - m;

	if (k & 1) {
		int ct = 0;	
		REP(i, 1, n) ct += d[i];
		w = ct / 2;
		if (!(t & 1) && ((m ^ ct / 2) & 1)) w += (ct ? 1 : 3);
	} else {
		w = (!(t & 1) && (m & 1));
	}
	report(s - w);

	if (k == 3) {
		vector<int> h;
		REP(i, 1, n)
			if (d[i]) h.pb(i);
		CUP(i, 0, SZ(h))
			if (i & 1) rev(h[i], h[i - 1]);
		REP(i, 1, n) assert(!d[i]);
		REP(i, 1, n) {
			vector<int> h;
			REP(j, i + 1, n)
				if (g[i][j]) h.pb(j);
			CUP(j, 0, SZ(h)) {
				if (j & 1) continue;
				int x = h[j], y = h[j + 1];
				rev(x, y), rev(x, i), rev(y, i), o.pb((vector<int>){i, x, y});
			}
		}
	}
	if (SZ(o) <= p) {
		for (auto x : o) invert(x);
	}
}