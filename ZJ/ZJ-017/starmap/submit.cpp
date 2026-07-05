#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

mt19937_64 rnd(chrono::steady_clock().now().time_since_epoch().count());

int subid;

void init(int c, int t) {
	subid = c;
	return;
}

inline void _invert(vector<int> p) {
	for (auto &u: p) {
		++u;
	}
	invert(p);
}

int sum[1 << 27];

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	for (int i = 0; i < m; ++i) {
		--u[i], --v[i];
	}
	if (k == 3) {
		vector<set<int>> S(n);
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j < n; ++j) {
				if (j == i) {
					continue;
				}
				S[i].emplace(j);
			}
		}
		for (int i = 0; i < m; ++i) {
			S[u[i]].erase(v[i]);
			S[v[i]].erase(u[i]);
		}
		vector<vector<int>> ans;
		while (1) {
			int u = -1;
			for (int i = 0; i < n; ++i) {
				if (S[i].size() > 1) {
					u = i;
					break;
				}
			}
			if (u == -1) {
				break;
			}
			int v = *S[u].begin(), w = *next(S[u].begin());
			S[u].erase(v);
			S[u].erase(w);
			S[v].erase(u);
			S[w].erase(u);
			if (S[v].count(w)) {
				S[v].erase(w);
				S[w].erase(v);
			} else {
				S[v].emplace(w);
				S[w].emplace(v);
			}
			ans.emplace_back(vector<int>{u, v, w});
		}
		int sum = 0;
		for (int i = 0; i < n; ++i) {
			for (int j = i + 1; j < n; ++j) {
				if (!S[i].count(j)) {
					++sum;
				}
			}
		}
		report(sum);
		for (auto u: ans) {
			_invert(u);
		}
		return;
	}
	if (subid <= 2) {
		vector<vector<int>> id(n, vector<int>(n, 0));
		int cnt = 0;
		for (int i = 0; i < n; ++i) {
			for (int j = i + 1; j < n; ++j) {
				id[i][j] = cnt++;
			}
		}
		vector<int> p(cnt);
		vector<set<int>> q(cnt);
		for (int i = 0; i < (1 << n); ++i) {
			if (__builtin_popcount(i) != k) {
				continue;
			}
			int msk = 0;
			for (int j = 0; j < n; ++j) {
				if (!(i & (1 << j))) {
					continue;
				}
				for (int k = j + 1; k < n; ++k) {
					if (!(i & (1 << k))) {
						continue;
					}
					msk |= (1 << id[j][k]);
				}
			}
			set<int> S;
			S.emplace(i);
			for (int j = cnt - 1; ~j; --j) {
				if (msk & (1 << j)) {
					if (!p[j]) {
						p[j] = msk;
						q[j] = S;
						break;
					}
					msk ^= p[j];
					for (auto u: q[j]) {
						if (S.count(u)) {
							S.erase(u);
						} else {
							S.emplace(u);
						}
					}
				}
			}
		}
		int X = 0;
		for (int i = 0; i < m; ++i) {
			X |= (1 << id[u[i]][v[i]]);
		}
		int t = 0;
		for (int i = 0; i < cnt; ++i) {
			if (p[i]) {
				p[t] = p[i];
				q[t] = q[i];
				++t;
			}
		}
		int ans = 0, pos = 0;
		if (t == cnt) {
			ans = t;
			for (int i = 0; i < t; ++i) {
				if (!(X & (1 << i))) {
					X ^= p[i];
					pos ^= (1 << i);
				}
			}
		} else {
			sum[0] = X;
			for (int i = 1, o = 0; i < (1 << t); i <<= 1, ++o) {
				for (int j = 0; j < i; ++j) {
					sum[i + j] = sum[j] ^ p[o];
				}
			}
			for (int i = 0; i < (1 << t); ++i) {
				if (__builtin_popcount(sum[i]) > ans) {
					ans = __builtin_popcount(sum[i]);
					pos = i;
				}
			}
		}
		report(ans);
		set<int> S;
		for (int i = 0; i < t; ++i) {
			if (pos & (1 << i)) {
				for (auto u: q[i]) {
					if (S.count(u)) {
						S.erase(u);
					} else {
						S.emplace(u);
					}
				}
			}
		}
		for (auto u: S) {
			vector<int> p;
			for (int i = 0; i < n; ++i) {
				if (u & (1 << i)) {
					p.emplace_back(i);
				}
			}
			_invert(p);
		}
		return;
	}
	if (subid <= 4) {
		vector<vector<int>> id(n, vector<int>(n, 0));
		int cnt = 0;
		for (int i = 0; i < n; ++i) {
			for (int j = i + 1; j < n; ++j) {
				id[i][j] = cnt++;
			}
		}
		bitset<153> b;
		vector<bitset<153>> p(cnt);
		vector<bool> vis(cnt, 0);
		vector<unordered_set<int>> q(cnt);
		for (int i = 0; i < (1 << n); ++i) {
			if (__builtin_popcount(i) != k) {
				continue;
			}
			bool flg = 0;
			start:;
			bitset<153> msk;
			for (int j = 0; j < n; ++j) {
				if (!(i & (1 << j))) {
					continue;
				}
				for (int k = j + 1; k < n; ++k) {
					if (!(i & (1 << k))) {
						continue;
					}
					msk[id[j][k]] = 1;
				}
			}
			unordered_set<int> S;
			S.emplace(i);
			for (int j = cnt - 1; ~j; --j) {
				if (msk[j]) {
					if (!vis[j]) {
						if (!flg) {
							flg = 1;
							goto start;
						}
						vis[j] = 1;
						p[j] = msk;
						q[j] = S;
						break;
					}
					msk ^= p[j];
					if (flg) {
						for (auto u: q[j]) {
							if (S.count(u)) {
								S.erase(u);
							} else {
								S.emplace(u);
							}
						}
					}
				}
			}
		}
		bitset<153> X;
		for (int i = 0; i < m; ++i) {
			X[id[u[i]][v[i]]] = 1;
		}
		vector<int> s(cnt);
		for (int i = 0; i < cnt; ++i) {
			s[i] = i;
		}
		int ans = 0;
		bitset<153> S, T;
		for (int t = 0; t < 2000; ++t) {
			shuffle(s.begin(), s.end(), rnd);
			vector<bitset<153>> np(cnt);
			vector<bitset<153>> nq(cnt);
			vector<bool> nvis(cnt);
			for (int i = 0; i < cnt; ++i) {
				if (!vis[i]) {
					continue;
				}
				bitset<153> cur = p[i];
				bitset<153> curq;
				curq[i] = 1;
				for (int _j = 0; _j < cnt; ++_j) {
					int j = s[_j];
					if (cur[j]) {
						if (!nvis[j]) {
							nvis[j] = 1;
							np[j] = cur;
							nq[j] = curq;
							break;
						}
						cur ^= np[j];
						curq ^= nq[j];
					}
				}
			}
			for (int _i = 0; _i < cnt; ++_i) {
				int i = s[_i];
				if (!X[i]) {
					X ^= np[i];
					S ^= nq[i];
				}
			}
			if ((int)X.count() > ans) {
				ans = X.count();
				T = S;
			}
		}
		report(ans);
		set<int> A;
		for (int i = 0; i < cnt; ++i) {
			if (T[i]) {
				for (auto u: q[i]) {
					if (A.count(u)) {
						A.erase(u);
					} else {
						A.emplace(u);
					}
				}
			}
		}
		for (auto u: A) {
			vector<int> p;
			for (int i = 0; i < n; ++i) {
				if (u & (1 << i)) {
					p.emplace_back(i);
				}
			}
			_invert(p);
		}
		return;
	}
	{
		vector<vector<int>> id(n, vector<int>(n, 0));
		int cnt = 0;
		for (int i = 0; i < n; ++i) {
			for (int j = i + 1; j < n; ++j) {
				id[i][j] = cnt++;
			}
		}
		bitset<2415> b;
		vector<bitset<2415>> p(cnt);
		vector<bool> vis(cnt, 0);
		vector<unordered_set<int>> q(cnt);
		for (int i = 0; i < 20000; ++i) {
			set<int> S;
			while ((int)S.size() < k) {
				S.emplace(rnd() % n);
			}
			bitset<2415> msk;
			for (auto u: S) {
				for (auto v: S) {
					if (u < v) {
						msk[id[u][v]] = 1;
					}
				}
			}
			for (int j = cnt - 1; ~j; --j) {
				if (msk[j]) {
					if (!vis[j]) {
						vis[j] = 1;
						p[j] = msk;
						break;
					}
					msk ^= p[j];
				}
			}
		}
		bitset<2415> X;
		for (int i = 0; i < m; ++i) {
			X[id[u[i]][v[i]]] = 1;
		}
		vector<int> s(cnt);
		for (int i = 0; i < cnt; ++i) {
			s[i] = i;
		}
		int ans = 0;
		for (int t = 0; t < 1000; ++t) {
			shuffle(s.begin(), s.end(), rnd);
			vector<bitset<2415>> np(cnt);
			vector<bool> nvis(cnt);
			for (int i = 0; i < cnt; ++i) {
				if (!vis[i]) {
					continue;
				}
				bitset<2415> cur = p[i];
				for (int _j = 0; _j < cnt; ++_j) {
					int j = s[_j];
					if (cur[j]) {
						if (!nvis[j]) {
							nvis[j] = 1;
							np[j] = cur;
							break;
						}
						cur ^= np[j];
					}
				}
			}
			for (int _i = 0; _i < cnt; ++_i) {
				int i = s[_i];
				if (!X[i]) {
					X ^= np[i];
				}
			}
			if ((int)X.count() > ans) {
				ans = X.count();
			}
		}
		report(ans);
	}
}
