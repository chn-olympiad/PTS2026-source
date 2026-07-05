#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const int N = 205;
const int K = 3005;

int c, T, n, k;

string s;

namespace sub1 {
	const int N = 55;
	const int K = 505;

	bitset<K> f[N + K][N][40], g[N + K][N][40];
	int border[N];

	int cnt1[N], cnt2[N], nxt[N], cntp[N], sp;

	inline void init() {
		memset(border, 0, sizeof(border));
		memset(cnt1, 0, sizeof(cnt1));
		memset(cnt2, 0, sizeof(cnt2));
		memset(nxt, 0, sizeof(nxt));
		memset(cntp, 0, sizeof(cntp));
		sp = 0;
		border[0] = -1;
		for (int i = 1, j = -1; i <= n; ++i) {
			while (~j && s[i - 1] != s[j]) {
				j = border[j];
			}
			border[i] = ++j;
		}
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j <= i; ++j) {
				string t = "";
				for (int k = j; k <= i; ++k) {
					t += s[k];
				}
				if (t < s) {
					++cnt1[i];
				}
			}
			for (int j = 0; j <= i; ++j) {
				string t = "";
				for (int k = j; k < i; ++k) {
					t += s[k];
				}
				if (s[i] == '0') {
					t += "1";
				} else {
					t += "0";
				}
				if (t < s) {
					++cnt2[i];
				}
			}
			{
				int j = i;
				while (~j && s[i] == s[j]) {
					j = border[j];
				}
				nxt[i] = j + 1;
			}
			for (int j = 0; j <= i - nxt[i]; ++j) {
				string t = "";
				for (int k = j; k < i; ++k) {
					t += s[k];
				}
				if (s[i] == '0') {
					t += "1";
				} else {
					t += "0";
				}
				if (t < s) {
					++cntp[i];
				}
			}
		}
		for (int i = 0; i < n - border[n]; ++i) {
			string t = "";
			for (int j = i; j < n; ++j) {
				t += s[j];
			}
			if (t < s) {
				++sp;
			}
		}
	}

	int P;

	inline void dfs(int op, int i, int j, int p, int k) {
		if (i == 0) {
			return;
		}
		if (op == 1) {
			for (int tj = 0; tj <= min(i, n - 1); ++tj) {
				for (int tp = 0; tp <= P; ++tp) {
					if (tj == n - 1) {
						if (j == border[n] && tp + sp == p && cnt1[tj] + tp <= k && g[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(1, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
						if (j == border[n] && tp + sp == p && cnt1[tj] + tp <= k && f[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(0, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
					} else {
						if (tj + 1 == j && tp == p && cnt1[tj] + tp <= k && g[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(1, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
					}
					if (nxt[tj] == j && tp + cntp[tj] == p && cnt2[tj] + tp <= k && g[i - 1][tj][tp][k - (cnt2[tj] + tp)]) {
						dfs(1, i - 1, tj, tp, k - (cnt2[tj] + tp));
						cout << (char)(s[tj] ^ 1);
						return;
					}
				}
			}
		} else {
			for (int tj = 0; tj <= min(i, n - 1); ++tj) {
				for (int tp = 0; tp <= P; ++tp) {
					if (tj != n - 1) {
						if (tj + 1 == j && tp == p && cnt1[tj] + tp <= k && f[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(0, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
					}
					if (nxt[tj] == j && tp + cntp[tj] == p && cnt2[tj] + tp <= k && f[i - 1][tj][tp][k - (cnt2[tj] + tp)]) {
						dfs(0, i - 1, tj, tp, k - (cnt2[tj] + tp));
						cout << (char)(s[tj] ^ 1);
						return;
					}
				}
			}
		}
	}

	inline void solve() {
		init();
		memset(f, 0, sizeof(f));
		memset(g, 0, sizeof(g));
		f[0][0][0][0] = 1;
		P = 1;
		while (P * (P - 1) / 2 <= k) {
			++P;
		}
		for (int i = 1; i <= n + k; ++i) {
			for (int j = 0; j <= min(i, n - 1); ++j) {
				for (int p = 0; p <= P; ++p) {
					if (j == n - 1) {
						if (p + sp <= P) {
							g[i][border[n]][p + sp] |= (f[i - 1][j][p] | g[i - 1][j][p]) << (cnt1[j] + p);
						}
					} else {
						f[i][j + 1][p] |= f[i - 1][j][p] << (cnt1[j] + p);
						g[i][j + 1][p] |= g[i - 1][j][p] << (cnt1[j] + p);
					}
					if (p + cntp[j] <= P) {
						f[i][nxt[j]][p + cntp[j]] |= f[i - 1][j][p] << (cnt2[j] + p);
						g[i][nxt[j]][p + cntp[j]] |= g[i - 1][j][p] << (cnt2[j] + p);
					}
				}
			}
			for (int j = 0; j <= min(i, n - 1); ++j) {
				for (int p = 0; p <= P; ++p) {
					if (g[i][j][p][k]) {
						dfs(1, i, j, p, k);
						cout << "\n";
						return;
					}
				}
			}
		}
		cout << "Impossible\n";
	}
}

namespace sub2 {
	const int N = 55;
	const int K = 2005;

	bitset<K> f[N + K][N][1], g[N + K][N][1];
	int border[N];

	int cnt1[N], cnt2[N], nxt[N], cntp[N], sp;

	inline void init() {
		memset(border, 0, sizeof(border));
		memset(cnt1, 0, sizeof(cnt1));
		memset(cnt2, 0, sizeof(cnt2));
		memset(nxt, 0, sizeof(nxt));
		memset(cntp, 0, sizeof(cntp));
		sp = 0;
		border[0] = -1;
		for (int i = 1, j = -1; i <= n; ++i) {
			while (~j && s[i - 1] != s[j]) {
				j = border[j];
			}
			border[i] = ++j;
		}
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j <= i; ++j) {
				string t = "";
				for (int k = j; k <= i; ++k) {
					t += s[k];
				}
				if (t < s) {
					++cnt1[i];
				}
			}
			for (int j = 0; j <= i; ++j) {
				string t = "";
				for (int k = j; k < i; ++k) {
					t += s[k];
				}
				if (s[i] == '0') {
					t += "1";
				} else {
					t += "0";
				}
				if (t < s) {
					++cnt2[i];
				}
			}
			{
				int j = i;
				while (~j && s[i] == s[j]) {
					j = border[j];
				}
				nxt[i] = j + 1;
			}
			for (int j = 0; j <= i - nxt[i]; ++j) {
				string t = "";
				for (int k = j; k < i; ++k) {
					t += s[k];
				}
				if (s[i] == '0') {
					t += "1";
				} else {
					t += "0";
				}
				if (t < s) {
					++cntp[i];
				}
			}
		}
		for (int i = 0; i < n - border[n]; ++i) {
			string t = "";
			for (int j = i; j < n; ++j) {
				t += s[j];
			}
			if (t < s) {
				++sp;
			}
		}
	}

	int P;

	inline void dfs(int op, int i, int j, int p, int k) {
		if (i == 0) {
			return;
		}
		if (op == 1) {
			for (int tj = 0; tj <= min(i, n - 1); ++tj) {
				for (int tp = 0; tp <= P; ++tp) {
					if (tj == n - 1) {
						if (j == border[n] && tp + sp == p && cnt1[tj] + tp <= k && g[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(1, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
						if (j == border[n] && tp + sp == p && cnt1[tj] + tp <= k && f[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(0, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
					} else {
						if (tj + 1 == j && tp == p && cnt1[tj] + tp <= k && g[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(1, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
					}
					if (nxt[tj] == j && tp + cntp[tj] == p && cnt2[tj] + tp <= k && g[i - 1][tj][tp][k - (cnt2[tj] + tp)]) {
						dfs(1, i - 1, tj, tp, k - (cnt2[tj] + tp));
						cout << (char)(s[tj] ^ 1);
						return;
					}
				}
			}
		} else {
			for (int tj = 0; tj <= min(i, n - 1); ++tj) {
				for (int tp = 0; tp <= P; ++tp) {
					if (tj != n - 1) {
						if (tj + 1 == j && tp == p && cnt1[tj] + tp <= k && f[i - 1][tj][tp][k - (cnt1[tj] + tp)]) {
							dfs(0, i - 1, tj, tp, k - (cnt1[tj] + tp));
							cout << s[tj];
							return;
						}
					}
					if (nxt[tj] == j && tp + cntp[tj] == p && cnt2[tj] + tp <= k && f[i - 1][tj][tp][k - (cnt2[tj] + tp)]) {
						dfs(0, i - 1, tj, tp, k - (cnt2[tj] + tp));
						cout << (char)(s[tj] ^ 1);
						return;
					}
				}
			}
		}
	}

	inline void solve() {
		init();
		memset(f, 0, sizeof(f));
		memset(g, 0, sizeof(g));
		f[0][0][0][0] = 1;
		for (int i = 1; i <= n + k; ++i) {
			for (int j = 0; j <= min(i, n - 1); ++j) {
				for (int p = 0; p <= P; ++p) {
					if (j == n - 1) {
						if (p + sp <= P) {
							g[i][border[n]][p + sp] |= (f[i - 1][j][p] | g[i - 1][j][p]) << (cnt1[j] + p);
						}
					} else {
						f[i][j + 1][p] |= f[i - 1][j][p] << (cnt1[j] + p);
						g[i][j + 1][p] |= g[i - 1][j][p] << (cnt1[j] + p);
					}
					if (p + cntp[j] <= P) {
						f[i][nxt[j]][p + cntp[j]] |= f[i - 1][j][p] << (cnt2[j] + p);
						g[i][nxt[j]][p + cntp[j]] |= g[i - 1][j][p] << (cnt2[j] + p);
					}
				}
			}
			for (int j = 0; j <= min(i, n - 1); ++j) {
				for (int p = 0; p <= P; ++p) {
					if (g[i][j][p][k]) {
						dfs(1, i, j, p, k);
						cout << "\n";
						return;
					}
				}
			}
		}
		cout << "Impossible\n";
	}
}

namespace sub3 {
	const int N = 55;
	const int K = 2005;

	bitset<K> f[N + K][N], g[N + K][N];

	inline void dfs(int op, int i, int j, int k) {
		if (i == 0) {
			return;
		}
		if (op == 1) {
			for (int tj = 0; tj <= n - 1; ++tj) {
				if (j == 0 && i <= k && g[i - 1][tj][k - i]) {
					cout << "0";
					dfs(1, i - 1, tj, k - i);
					return;
				}
				if (tj == n - 1) {
					if (i >= n) {
						if (tj == j && n - 1 <= k && f[i - 1][tj][k - (n - 1)]) {
							cout << "1";
							dfs(0, i - 1, tj, k - (n - 1));
							return;
						}
						if (tj == j && n - 1 <= k && g[i - 1][tj][k - (n - 1)]) {
							cout << "1";
							dfs(1, i - 1, tj, k - (n - 1));
							return;
						}
					}
				} else {
					if (tj + 1 == j && i <= k && g[i - 1][tj][k - i]) {
						cout << "1";
						dfs(1, i - 1, tj, k - i);
						return;
					}
				}
			}
		} else {
			for (int tj = 0; tj <= n - 1; ++tj) {
				if (j == 0 && i <= k && f[i - 1][tj][k - i]) {
					cout << "0";
					dfs(0, i - 1, tj, k - i);
					return;
				}
				if (tj == n - 1) {
					if (i < n) {
						if (tj == j && i <= k && f[i - 1][tj][k - i]) {
							cout << "1";
							dfs(0, i - 1, tj, k - i);
							return;
						}
					}
				} else {
					if (tj + 1 == j && i <= k && f[i - 1][tj][k - i]) {
						cout << "1";
						dfs(0, i - 1, tj, k - i);
						return;
					}
				}
			}
		}
	}

	inline void solve() {
		memset(f, 0, sizeof(f));
		memset(g, 0, sizeof(g));
		f[0][n - 1][0] = 1;
		for (int i = 1; i <= n + k; ++i) {
			for (int j = 0; j <= n - 1; ++j) {
				f[i][0] |= f[i - 1][j] << i;
				g[i][0] |= g[i - 1][j] << i;
				if (j == n - 1) {
					if (i < n) {
						f[i][j] |= f[i - 1][j] << i;
					} else {
						g[i][j] |= (f[i - 1][j] | g[i - 1][j]) << (n - 1);
					}
				} else {
					f[i][j + 1] |= f[i - 1][j] << i;
					g[i][j + 1] |= g[i - 1][j] << i;
				}
			}
			for (int j = 0; j <= min(i, n - 1); ++j) {
				if (g[i][j][k]) {
					dfs(1, i, j, k);
					cout << "\n";
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
}

inline void solve() {
	cin >> n >> k >> s;
	if (4 <= c && c <= 6) {
		sub2::solve();
		return;
	}
	if (7 <= c && c <= 9) {
		sub3::solve();
		return;
	}
	if (n <= 50 && k <= 500) {
		sub1::solve();
		return;
	}
}

int main() {
	assert(freopen("string.in", "r", stdin));
	assert(freopen("string.out", "w", stdout));
	cin.tie(nullptr) -> sync_with_stdio(false);
	cin >> c >> T;
	while (T--) {
		solve();
	}
	return 0;
}
