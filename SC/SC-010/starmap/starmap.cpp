#include "starmap.h"

#include <bits/stdc++.h>
using namespace std;

const int N = 510;
int n, m, k, p;
int e[N][N];

void init(int c, int t) {
    return;
}

namespace BF {
	vector<vector<int>> vec;
	void Main() {
		vec.clear();
		for (int i = 0; i < 1 << n; i++)
			if (__builtin_popcount(i) == k) {
				vector<int> tmp;
				for (int j = 0; j < n; j++) if (i >> j & 1) tmp.push_back(j + 1);
				vec.push_back(tmp);
			}
		vector<vector<int>> ans;
		while (p--) {
			int mark = 0;
			for (auto i : vec) {
				int sz = i.size(), cnt = 0;
				for (int j = 0; j < sz; j++)
					for (int k = j + 1; k < sz; k++)
						cnt += e[i[j]][i[k]] * 2;
				int x = sz * (sz - 1) - cnt;
				if (x > cnt) {
					ans.push_back(i);
					mark = 1;
					for (int j = 0; j < sz; j++)
						for (int k = j + 1; k < sz; k++)
							e[i[j]][i[k]] ^= 1, e[i[k]][i[j]] ^= 1;
					break;
				}
			}
			if (!mark) break;
		}
		int mx = 0;
		for (int i = 1; i <= n; i++)
			for (int j = 1; j <= n; j++)
				mx += e[i][j];
		report(mx / 2);
		for (auto i : ans) invert(i);
	}
}

void starmap(int _n, int _m, int _k, int _p, std::vector<int> u, std::vector<int> v) {
	n = _n, m = _m, k = _k, p = _p;
	for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) e[i][j] = 0;
	for (int i = 0; i < m; i++) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
	if (n <= 8) return BF::Main();
}
