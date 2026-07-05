#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const int N = 205;
const int K = 3005;

int c, T, n, k;

string s;

namespace sub1 {
	bitset<K> f[N][100], g[N][100], tmpf[N][100], tmpg[N][100];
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

	inline void solve() {
		init();
		memset(f, 0, sizeof(f));
		memset(g, 0, sizeof(g));
		f[0][0][0] = 1;
		int P = 1;
		while (P * (P - 1) / 2 <= k) {
			++P;
		}
		for (int i = 1; i <= n + k; ++i) {
			for (int j = 0; j <= min(i, n - 1); ++j) {
				for (int p = 0; p <= P; ++p) {
					tmpf[j][p] = f[j][p];
					tmpg[j][p] = g[j][p];
					f[j][p].reset();
					g[j][p].reset();
				}
			}
			for (int j = 0; j <= min(i, n - 1); ++j) {
				for (int p = 0; p <= P; ++p) {
					if (j == n - 1) {
						if (p + sp <= P) {
							g[border[n]][p + sp] |= (tmpf[j][p] | tmpg[j][p]) << (cnt1[j] + p);
						}
					} else {
						f[j + 1][p] |= tmpf[j][p] << (cnt1[j] + p);
						g[j + 1][p] |= tmpg[j][p] << (cnt1[j] + p);
					}
					if (p + cntp[j] <= P) {
						f[nxt[j]][p + cntp[j]] |= tmpf[j][p] << (cnt2[j] + p);
						g[nxt[j]][p + cntp[j]] |= tmpg[j][p] << (cnt2[j] + p);
					}
				}
			}
			for (int j = 0; j <= min(i, n - 1); ++j) {
				for (int p = 0; p <= P; ++p) {
					if (g[j][p][k]) {
						cout << i << "\n";
						return;
					}
				}
			}
		}
		cout << "Impossible\n";
	}
}

inline void solve() {
	cin >> n >> k >> s;
	sub1::solve();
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
