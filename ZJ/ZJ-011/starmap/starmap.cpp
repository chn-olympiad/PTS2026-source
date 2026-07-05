#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

int c;

void init(int c, int t) {
	::c = c;
	return;
}

const int N = 500 + 5, M = N * N;

int d[N];

int n, m, k, p;
int a[M], b[M];

namespace case1 {
	int mp[N][N];
	void solve() {
		memset(mp, 0, sizeof(mp));
		for (int i = 1; i <= n; ++i) {
			d[i] = 0;
		}
		for (int i = 1; i <= m; ++i) {
			mp[a[i]][b[i]] = 1;
		}
		int sum = 0;
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (!mp[i][j]) {
					++sum;
					d[i] ^= 1, d[j] ^= 1;
				}
			}
		}
		int res = 0;

		if (~(k * (k - 1) >> 1) & 1 && (sum & 1) != (res & 1)) {
			++res;
		}
		report((n * (n - 1) >> 1) - res);
	}
}

namespace case2 {
	int mp[N][N];
	void solve() {
		memset(mp, 0, sizeof(mp));
		for (int i = 1; i <= m; ++i) {
			mp[a[i]][b[i]] = 1;
		}
		report(n * (n - 1) >> 1);
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (!mp[i][j]) {
					invert({i, j});
				}
			}
		}
	}
}
namespace case3 {
	int mp[N][N], tmp[N][N];
/*
	vector<vector<int>> opt;

	void dd(vector<int> vec) {
		opt.push_back(vec);
	}

	void rev(int u0, int u1, int u2, int u3) {
		array<int, 4> u = {u0, u1, u2, u3};
		// assert(u[0] != u[3]);
		for (int i = 0; i < 4; ++i) {
			for (int j = i + 1; j < 4; ++j) {
				assert(u[i] != u[j]);
			}
		}
		vector<int> tmp;
		for (int i = 1, j = 1; i <= k - 2; ++i, ++j) {
			while (j == u[0] || j == u[1] || j == u[2] || j == u[3]) {
				++j;
			}
			tmp.push_back(j);
		}
		for (int i : {0, 2}) {
			for (int j : {1, 3}) {
				tmp.push_back(u[i]);
				tmp.push_back(u[j]);
				dd(tmp);
				tmp.pop_back();
				tmp.pop_back();
			}
		}
		for (int i = 0; i < 4; ++i) {
			int v = u[(i + 1) % 4], w = u[i];
			if (v > w) {
				swap(v, w);
			}
			mp[v][w] ^= 1;
		}
	}*/

/*	int pt[N];

	int stk[N], tp;

	int vis[N];

	void dfs(int u) {
		for (++pt[u]; pt[u] <= n; ++pt[u]) {
			if (!tmp[u][pt[u]] && !tmp[pt[u]][u] && u != pt[u]) {
				tmp[u][pt[u]] = tmp[pt[u]][u] = 1;
				dfs(pt[u]);
			}
		}
		stk[++tp] = u;
	}
*/
	void solve() {
		memset(mp, 0, sizeof(mp));
		for (int i = 1; i <= n; ++i) {
			d[i] = 0;
		}
		for (int i = 1; i <= m; ++i) {
			mp[a[i]][b[i]] = 1;
		}
		int sum = 0;
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (!mp[i][j]) {
					++sum;
					d[i] ^= 1, d[j] ^= 1;
				}
			}
		}
		int num = 0, res = 0;
		for (int i = 1; i <= n; ++i) {
			num += d[i];
		}
		num >>= 1;
		res = num;

		if ((sum ^ num) & 1 && ~(k * (k - 1) >> 1) & 1) {
			if (!num) {
				res += 2;
			}
			++res;
		}
		report((n * (n - 1) >> 1) - res);
/*
		if ((sum ^ num) & 1 && (k * (k - 1) >> 1) & 1) {
			vector<int> tmp;
			for (int i = 1; i <= k; ++i) {
				tmp.push_back(i);
			}
			dd(tmp);
			for (int i = 1; i <= k; ++i) {
				for (int j = i + 1; j <= k; ++j) {
					mp[i][j] ^= 1;
				}
			}
		}
		stack<array<int, 2>> s1;
		stack<array<int, 3>> s2;
		stack<array<int, 3>> s3;
		for (int i = 1; i <= n; ++i) {
			if (!vis[i]) {
				for (int j = 1; j <= n; ++j) {
					for (int k = 1; k <= n; ++k) {
						tmp[j][k] = mp[j][k];
					}
				}
				for (int j = 1; j <= n; ++j) {
					pt[j] = 0;
				}
				tp = 0;
				dfs(i);
				if (tp == 1) {
					continue;
				}
				reverse(stk + 1, stk + tp + 1);
				if (stk[tp] == stk[1]) {
					int c1 = 2, c2 = 3;
					for (int j = 1; j <= tp; ++j) {
						cerr << stk[j] << ' ';
					}
					cerr << '\n';
					for (int j = 4; j < tp; j += 2) {
						if (stk[1] == stk[j]) {
							rev(stk[c1], stk[c2], stk[j], stk[j + 1]);
							c2 = j + 2;
						}
						else if (stk[1] == stk[j + 1] && j + 1 != tp) {
							rev(stk[c2], stk[j], stk[j + 1], stk[j + 2]);
						}
						else {
							rev(stk[1], stk[c1], stk[c2], stk[j]);
							c1 = j;
							c2 = j + 1;
						}
					}
					cerr << "====\n";
					if (~tp & 1) {
						vis[stk[1]] = vis[stk[c1]] = vis[stk[c2]] = 1;
						s3.push({stk[1], stk[c1], stk[c2]});
					}
				}
				else {
					int c1 = 2, c2 = 3;
					for (int j = 1; j <= tp; ++j) {
						cerr << stk[j] << ' ';
					}
					cerr << '\n';
					for (int j = 4; j <= tp; j += 2) {
						if (stk[1] == stk[j]) {
							rev(stk[c1], stk[c2], stk[j], stk[j + 1]);
							c2 = j + 2;
						}
						else if (stk[1] == stk[j + 1] && j + 1 != tp) {
							rev(stk[c2], stk[j], stk[j + 1], stk[j + 2]);
						}
						else {
							rev(stk[1], stk[c1], stk[c2], stk[j]);
							c1 = j;
							c2 = j + 1;
						}
					}
					if (tp & 1) {
						vis[stk[1]] = vis[stk[c1]] = vis[stk[c2]] = 1;
						s2.push({stk[1], stk[c1], stk[c2]});
					}
					else {
						vis[stk[1]] = vis[stk[c1]] = 1;
						s1.push({stk[1], stk[c1]});
					}
				}
			}
		}
		while (s3.size() >= 2) {
			array<int, 3> t1 = s3.top(); s3.pop();
			array<int, 3> t2 = s3.top(); s3.pop();
			rev(t1[0], t2[0], t2[1], t1[1]);
			rev(t1[2], t1[0], t2[0], t2[2]);
			rev(t1[2], t1[1], t2[1], t2[2]);
		}
		if (s3.size() && s2.size()) {
			array<int, 3> t1 = s3.top(); s3.pop();
			array<int, 3> t2 = s2.top(); s2.pop();
			rev(t1[0], t2[0], t2[1], t1[2]);
			rev(t2[0], t1[0], t1[1], t1[2]);
			rev(t2[0], t1[2], t2[1], t2[2]);
		}
		if (s3.size() && s1.size()) {
			array<int, 3> t1 = s3.top(); s3.pop();
			array<int, 2> t2 = s1.top(); s1.pop();
			rev(t1[0], t2[0], t2[1], t1[2]);
			rev(t2[0], t1[0], t1[1], t1[2]);
			s2.push({t2[0], t1[2], t2[1]});
		}
		while (s2.size() >= 2) {
			array<int, 3> t1 = s2.top(); s2.pop();
			array<int, 3> t2 = s2.top(); s2.pop();
			rev(t1[1], t1[2], t2[2], t2[1]);
			rev(t1[0], t1[1], t2[1], t2[0]);
		}
		sort(opt.begin(), opt.end());
		int len = unique(opt.begin(), opt.end()) - opt.begin();
		if (len <= p) {
			for (int i = 0; i < len; ++i) {
				invert(opt[i]);
			}
		}*/
	}
}

namespace case4 {
	int mp[N][N];

	int pt[N];

	int stk[N * N], tp;

	int vis[N];

	bool dfsc(int u, int bg) {
		vis[u] = 1;
		stk[++tp] = u;
		if (d[u] && u != bg) {
			return 1;
		}
		for (int i = 1; i <= n; ++i) {
			if (!mp[i][u] && !mp[u][i] && !vis[i]) {
				if (dfsc(i, bg)) {
					return 1;
				}
			}
		}
		--tp;
		return 0;
	}

	void dfs(int u) {
		for (++pt[u]; pt[u] <= n; ++pt[u]) {
			if (!mp[u][pt[u]] && !mp[pt[u]][u] && u != pt[u]) {
				mp[u][pt[u]] = mp[pt[u]][u] = 1;
				dfs(pt[u]);
			}
		}
		stk[++tp] = u;
	}
	void solve() {
		memset(mp, 0, sizeof(mp));
		for (int i = 1; i <= n; ++i) {
			d[i] = 0;
			pt[i] = 0;
		}
		for (int i = 1; i <= m; ++i) {
			mp[a[i]][b[i]] = 1;
		}
		int sum = 0;
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (!mp[i][j]) {
					++sum;
					d[i] ^= 1, d[j] ^= 1;
				}
			}
		}
		int num = 0, res = 0;
		for (int i = 1; i <= n; ++i) {
			num += d[i];
		}
		num >>= 1;
		res = num;

		if ((sum ^ num) & 1 && ~(k * (k - 1) >> 1) & 1) {
			if (!num) {
				res += 2;
			}
			++res;
		}
		report((n * (n - 1) >> 1) - res);

		for (int i = 1; i <= n; ++i) {
			if (d[i]) {
				for (int j = 1; j <= n; ++j) {
					vis[j] = 0;
				}
				tp = 0;
				dfsc(i, i);
				d[stk[1]] ^= 1, d[stk[tp]] ^= 1;
				for (int j = 2; j <= tp; ++j) {
					mp[stk[j - 1]][stk[j]] = mp[stk[j]][stk[j - 1]] = 1;
				}
				for (int j = 2; j < tp; ++j) {
					invert({stk[1], stk[j], stk[j + 1]});
				}
			}
		}
		for (int i = 1; i <= n; ++i) {
			if (!d[i]) {
				tp = 0;
				dfs(i);
				for (int j = 2; j < tp - 1; ++j) {
					if (stk[1] == stk[j + 1]) {
						j += 2;
					}
					invert({stk[1], stk[j], stk[j + 1]});
				}
			}
		}
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	::n = n, ::m = m, ::k = k, ::p = p;
	for (int i = 1; i <= m; ++i) {
		a[i] = u[i - 1], b[i] = v[i - 1];
	}
	if (k == 2) {
		case2::solve();
	}
	else if (k == 3) {
		case4::solve();
	}
	else if (k & 1) {
		case3::solve();
	}
	else {
		case1::solve();
	}
}
