#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N = 500;

int C;
bitset<N + 10> bit[N + 10];
vector<vector<int> > chg;

void init(int c, int t) {
	C = c; return;
}

void report(int c);

void invert(std::vector<int> s);

void Invert(vector<int> s) {
	chg.push_back(s); bitset<N + 10> tmp; tmp.reset();
	for (int i = 0; i < (int)s.size(); ++i) tmp[s[i]] = 1;
	for (int i = 0; i < (int)s.size(); ++i) bit[s[i]] ^= tmp;
}

void Invert3(vector<int> s) {
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			bit[s[i]][s[j]] = bit[s[i]][s[j]] ^ 1;
		}
	}
	chg.push_back(s);
}

int cal(vector<int> s) {
	int res = 0;
	for (int i = 0; i < (int)s.size(); ++i) {
		for (int j = i + 1; j < (int)s.size(); ++j) {
			if (bit[s[i]][s[j]]) --res;
			else ++res;
		}
	}
	return res;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for (int i = 1; i <= n; ++i) bit[i].reset();
	for (int i = 0; i < m; ++i) bit[u[i]][v[i]] = bit[v[i]][u[i]] = 1;
	chg.clear(); int ans = m;
	if (1 <= C && C <= 4) {
		int lst = 0;
		while (true) {
			int flag = 0, flag2 = 0;
			for (int i = 0; i < (1 << n); ++i) {
				vector<int> s;
				for (int j = 0; j < n; ++j) {
					if (i & (1 << j)) s.push_back(j + 1);
				}
				if ((int)s.size() != k) continue;
				int tmp = cal(s);
				if (tmp > 0) {
					ans += tmp, Invert(s), flag = 1;
				}
			}
			for (int i = 0; i < (1 << n); ++i) {
				vector<int> s;
				for (int j = 0; j < n; ++j) {
					if (i & (1 << j)) s.push_back(j + 1);
				}
				if ((int)s.size() != k) continue;
				int tmp = cal(s);
				if (tmp > 0) {
					ans += tmp, Invert(s), flag = 1;
				}
				if (tmp == 0) Invert(s), flag2 = 1;
			}
			if (!flag2) break;
			if (flag) {
				lst = 0; continue;
			}
			++lst;
			if (lst >= 2) break;
		}
		report(ans);
		for (vector<int> tmp : chg) invert(tmp);
	}
	else if (k <= 3) {
		for (int i = 3; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (!bit[i][j]) {
					vector<int> s = {i, j, 1};
					ans += cal(s); Invert3(s);
				}
			}
		}
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				for (int k = j + 1; k <= n; ++k) {
					vector<int> s = {i, j, k}; int tmp = cal(s);
					if (tmp > 0) ans += tmp, Invert3(s);
				}
			}
		}
		report(ans);
		for (vector<int> tmp : chg) invert(tmp);
	}
	else {
		int tot = n * (n - 1) / 2, t = k * (k - 1) / 2;
		report((tot - m) - (tot - m) % t + m); 
	}
}
