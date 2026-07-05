#include <bits/stdc++.h>
#include "starmap.h"
#define FOR(i, l, r) for (int i = (l); i <= (r); ++i)
#define ROF(i, r, l) for (int i = (r); i >= (l); --i)
#define PII pair<int, int>
#define SZ(v) int((v).size())
#define allc(v) (v).begin(), (v).end()
#define popc(x) __builtin_popcount(x)
#define MP make_pair
#define PB push_back
#define FI first
#define SE second
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
const int N = 5e2 + 5;
void init(int c, int t) { return; }
bool a[N][N];
vector<int> all;
int n, m, k, p;
void solveBF() {
	vector<vector<int>> allv;
	int now = m;
	FOR (_, 1, p) {
		int ptn = 0, val = 0;
		for (int x: all) {
			int t = 0;
			FOR (u, 0, n - 1) {
				FOR (v, u + 1, n - 1) {
					if (((x >> u) & 1) && ((x >> v) & 1)) {
						if (a[u][v]) --t;
						else ++t;
					} 
				}
			}
			if (t > val) val = t, ptn = x;
		}
		if (!val) {
			report(now);
			for (vector<int> v: allv) invert(v);
			return;
		}
		vector<int> vec;
		FOR (u, 0, n - 1) if ((ptn >> u) & 1) vec.PB(u + 1);
		allv.PB(vec);
		FOR (u, 0, n - 1) {
			FOR (v, u + 1, n - 1) {
				if (((ptn >> u) & 1) && ((ptn >> v) & 1)) {
					a[u][v] ^= 1, a[v][u] ^= 1;
				} 
			}
		}
		now += val;
	}
	report(now);
	for (vector<int> v: allv) invert(v);
}
void solvet() {
	int d0 = 0, d1 = 0;
	FOR (i, 0, n - 1) {
		int cnt = 0;
		FOR (j, 0, n - 1) {
			if (i == j) continue;
			cnt += !a[i][j];
		}
		if (cnt & 1) ++d0;
		else ++d1;
	}
	report(n * (n - 1) / 2 - d0 / 2);
	return;
	FOR (i, 0, n - 1) {
		FOR (j, 0, n - 1) {
			FOR (k, 0, n - 1) {
				if (i == j || i == k || j == k) continue;
				if (a[i][j] || a[j][k] || a[i][k]) continue;				
				invert({i + 1, j + 1, k + 1});
				a[i][j] = a[j][k] = a[i][k] = 1;
				a[j][i] = a[k][j] = a[k][i] = 1;
			}
		} 
	}
	FOR (i, 0, n - 1) {
		int eld = 0;
		FOR (j, 0, n - 1) {
			if (i == j) continue;
			if (!a[i][j]) ++eld;
		}
		// if (eld > 1) cerr << i << ' ';
		// assert(eld <= 1);
	}
	// cerr << '\n';
}
void starmap(int _n, int _m, int _k, int _p, vector<int> u, vector<int> v) {
	n = _n, m = _m, k = _k, p = _p;
	memset(a, 0, sizeof(a));
	FOR (i, 0, m - 1) --u[i], --v[i], a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
	all.clear();
	FOR (i, 0, (1 << n) - 1) if (popc(i) == k) all.PB(i);
	if (k == 3) return solvet();
	if (n <= 8)  return solveBF();
	int d0 = 0, d1 = 0;
	FOR (i, 0, n - 1) {
		int cnt = 0;
		FOR (j, 0, n - 1) {
			if (i == j) continue;
			cnt += !a[i][j];
		}
		if (cnt & 1) ++d0;
		else ++d1;
	}
	if (k & 1) report(n * (n - 1) / 2 - d0 / 2);
	else report(n * (n - 1) / 2);
}