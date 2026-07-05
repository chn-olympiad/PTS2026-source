#include <bits/stdc++.h>
#define fst first
#define scd second
#define pb emplace_back
#define mkp make_pair
#define mems(a, x) memset((a), (x), sizeof(a))

using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;
using ldb = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

const int maxn = 410;

int n, m, fail[maxn][maxn >> 1], nxt[maxn][maxn >> 1][2], le[maxn], tot, nt, a[maxn], b[maxn], ch[maxn][2];
char s[maxn], t[maxn][maxn >> 1];
bool can[maxn];
vector<int> G[maxn];
vector<ull> f[3310][maxn][2];

inline void check(string ans) {
	bool fl = 0;
	int m = (int)ans.size();
	string a = "";
	for (int i = 1; i <= n; ++i) {
		a += s[i];
	}
	for (int i = 0; i + n - 1 < m; ++i) {
		string t = "";
		for (int j = 0; j < n; ++j) {
			t += ans[i + j];
		}
		fl |= (t == a);
	}
	assert(fl);
	int cnt = 0;
	for (int i = 0; i < m; ++i) {
		string t = "";
		for (int j = i; j < m; ++j) {
			t += ans[j];
			cnt += (t < a);
		}
	}
	assert(cnt == ::m);
}

void solve() {
	scanf("%d%d%s", &n, &m, s + 1);
	mems(fail, 0);
	mems(nxt, 0);
	mems(t, 0);
	mems(a, 0);
	mems(b, 0);
	mems(ch, 0);
	for (int i = 1; i <= nt; ++i) {
		vector<int>().swap(G[i]);
	}
	tot = nt = 0;
	for (int i = 1; i <= n; ++i) {
		le[++tot] = i;
		for (int j = 1; j <= i; ++j) {
			t[tot][j] = s[j];
		}
		t[tot][i + 1] = '\0';
	}
	for (int i = 1; i <= n; ++i) {
		if (s[i] == '1') {
			le[++tot] = i;
			for (int j = 1; j <= i; ++j) {
				t[tot][j] = s[j];
			}
			t[tot][i] = '0';
			t[tot][i + 1] = '\0';
		}
	}
	for (int k = 1; k <= tot; ++k) {
		int l = le[k];
		for (int i = 2, j = 0; i <= l; ++i) {
			while (j && t[k][i] != t[k][j + 1]) {
				j = fail[k][j];
			}
			j += (t[k][i] == t[k][j + 1]);
			fail[k][i] = j;
		}
		for (int i = 0; i <= l; ++i) {
			for (int j = 0; j <= 1; ++j) {
				int p = i;
				while (p && t[k][p + 1] != '0' + j) {
					p = fail[k][p];
				}
				p += (t[k][p + 1] == '0' + j);
				nxt[k][i][j] = p;
			}
		}
	}
	vector<int> a(tot + 1);
	queue<vector<int>> q;
	map<vector<int>, int> mp;
	q.push(a);
	mp[a] = ++nt;
	while (q.size()) {
		auto b = q.front();
		q.pop();
		int u = mp[b];
		can[u] = (b[n] == n);
		for (int i = 1; i <= tot; ++i) {
			if (b[i] == le[i]) {
				if (i < n) {
					++::a[u];
				} else if (i > n) {
					++::b[u];
				}
			}
		}
		for (int i = 0; i <= 1; ++i) {
			auto c = b;
			for (int j = 1; j <= tot; ++j) {
				c[j] = nxt[j][c[j]][i];
			}
			if (mp.find(c) == mp.end()) {
				mp[c] = ++nt;
				ch[u][i] = nt;
				G[nt].pb(u);
				q.push(c);
			} else {
				ch[u][i] = mp[c];
				G[mp[c]].pb(u);
			}
		}
	}
	int up = n + 100 + (n == 1 ? 0 : m / (n - 1) + 1);
	auto clear = [&]() -> void {
		for (int i = 0; i <= up; ++i) {
			for (int u = 1; u <= nt; ++u) {
				for (int o = 0; o <= 1; ++o) {
					vector<ull>().swap(f[i][u][o]);
				}
			}
		}
	};
	for (int i = 0; i <= up; ++i) {
		for (int u = 1; u <= nt; ++u) {
			for (int o = 0; o <= 1; ++o) {
				vector<ull>((m + 64) >> 6).swap(f[i][u][o]);
			}
		}
	}
	for (int i = 1; i <= nt; ++i) {
		f[0][i][can[i]][0] |= 1;
	}
	for (int i = 1; i <= up; ++i) {
		for (int u = 1; u <= nt; ++u) {
			int t = ::a[u] + ::b[u] * i;
			if (t > m) {
				continue;
			}
			for (int o = 0; o <= 1; ++o) {
				auto &B = f[i - 1][u][o];
				for (int p = 0; p < (int)B.size(); ++p) {
					ull x = B[p];
					while (x) {
						int j = (p << 6) | __lg(x);
						int nj = j + t;
						if (nj <= m) {
							for (int v : G[u]) {
								f[i][v][o | can[v]][nj >> 6] |= (1ULL << (nj & 63));
							}
						}
						x ^= (1ULL << __lg(x));
					}
				}
			}
		}
		if ((f[i][1][1][m >> 6] >> (m & 63)) & 1) {
			int u = 1, t = m, o = 1;
			string ans = "";
			for (int j = i; j; --j) {
				bool fl = 0;
				for (int p = 0; p <= 1; ++p) {
					if ((p | can[u]) != o) {
						continue;
					}
					for (int k = 0; k <= 1; ++k) {
						int v = ch[u][k];
						int x = t - ::a[v] - ::b[v] * j;
						if (x >= 0 && ((f[j - 1][v][p][x >> 6] >> (x & 63)) & 1)) {
							ans += (char)('0' + k);
							u = v;
							t = x;
							o = p;
							fl = 1;
							break;
						}
					}
					if (fl) {
						break;
					}
				}
			}
			printf("%s\n", ans.data());
			clear();
			check(ans);
			return;
		}
	}
	clear();
	puts("Impossible");
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int T = 1;
	scanf("%*d%d", &T);
	while (T--) {
		solve();
	}
	return 0;
}

