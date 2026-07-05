#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

int subid;

void init(int c, int t) {
	subid = c;
	return;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	vector<vector<int>> b(n + 1, vector<int>(n + 1, 0));
	for (int i = 0; i < m; ++i) {
		b[u[i]][v[i]] = b[v[i]][u[i]] = 1;
	}
	if (subid <= 4) {
		vector<vector<int>> ans;
		while (1) {
			for (int i = 0; i < (1 << n); ++i) {
				if (__builtin_popcount(i) != k) {
					continue;
				}
				vector<int> p;
				for (int j = 0; j < n; ++j) {
					if (i & (1 << j)) {
						p.emplace_back(j + 1);
					}
				}
				int cnt1 = 0, cnt2 = 0;
				for (auto u: p) {
					for (auto v: p) {
						if (u == v) {
							continue;
						}
						if (b[u][v]) {
							++cnt1;
						} else {
							++cnt2;
						}
					}
				}
				if (cnt2 > cnt1) {
					ans.emplace_back(p);
					for (auto u: p) {
						for (auto v: p) {
							b[u][v] ^= 1;
						}
					}
					goto end;
				}
			}
			break;
			end:;
		}
		int cnt = 0;
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (b[i][j]) {
					++cnt;
				}
			}
		}
		report(cnt);
		for (auto p: ans) {
			invert(p);
		}
		return;
	}
}
