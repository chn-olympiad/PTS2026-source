#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;;
void init(int c, int t) {
    return;
}
const int maxn = 5e2 + 2;
bitset<maxn> G[maxn], tmp;
vector<int> tt;
int ttc = 0;
set<vector<int>> opl;
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	opl.clear();
	for (int i = 1; i <= n; ++i)
		G[i] = 0;
	for (int i = 0; i < m; ++i)
		G[u[i]][v[i]] = 1,
		G[v[i]][u[i]] = 1;
	tt.resize(k);
	for (int i = 1; i <= n; ++i) {
		if (n - i + 1 < k) break;
		int ind = 0;
		for (int j = i + 1; j <= n; ++j)
			ind += G[i][j];
		tt[0] = i, ttc = 1;
		tmp = 0, tmp[i] = 1;
		for (int j = i + 1; j <= n; ++j)
			if (!G[i][j]) {
				tt[ttc++] = j,
				tmp[j] = 1;
				if (ttc == k) {
					for (int l = 0; l < k; ++l)
						G[tt[l]] ^= tmp;
					opl.emplace(tt);
					ttc = 1;
					tmp = 0, tmp[i] = 1;
				}
			}
		if (ttc > 1) {
			int x = tt[1]; ttc = 1;
			tmp = 0, tmp[i] = 1;
			for (int j = i + 1; ttc < k - 1; ++j)
				tt[ttc++] = j,
				tmp[j] = 1;
			tt[ttc++] = x,
			tmp[x] = 1;
			for (int l = 0; l < k; ++l)
				G[tt[l]] ^= tmp;
			opl.emplace(tt);
			ttc = 1;
			tmp = 0, tmp[i] = 1;
			for (int j = i + 1; j <= n; ++j)
				if (!G[i][j]) {
					tt[ttc++] = j,
					tmp[j] = 1;
					if (ttc == k) {
						for (int l = 0; l < k; ++l)
							G[tt[l]] ^= tmp;
						opl.emplace(tt);
						ttc = 1;
						tmp = 0, tmp[i] = 1;
					}
				}
		}
	}
	int ans = 0;
	for (int i = 1; i <= n; ++i) {
		G[i][i] = 0;
		ans += G[i].count();
	}
	ans >>= 1;
//	cerr << ans << '\n';
	report(ans);
	if ((int)opl.size() <= p) {
		for (vector<int> i : opl) {
//			for (int j : i)
//				cerr << j << ' '; cerr << '\n';
			invert(i);
		}
	}
}

// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
