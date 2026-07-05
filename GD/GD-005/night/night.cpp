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

namespace IO {
	const int maxn = 1 << 20;

	char ibuf[maxn], *iS, *iT;

	inline char gc() {
		if (iS == iT) {
			iS = ibuf;
			iT = ibuf + fread(ibuf, 1, maxn, stdin);
		}
		return iS == iT ? EOF : *iS++;
	}

	template<typename T = int>
	inline T read() {
		char c = gc();
		T x = 0;
		bool f = 0;
		while (c < '0' || c > '9') {
			f |= (c == '-');
			c = gc();
		}
		while ('0' <= c && c <= '9') {
			x = (x << 1) + (x << 3) + (c ^ 48);
			c = gc();
		}
		return f ? -x : x;
	}
}

using IO::read;

const int maxn = 255;

int n, m, a[maxn], b[maxn], test;

namespace Sub1 {
	int c[maxn], hd, tl, f[maxn];
	
	bool dfs(int d) {
		if (d == n - m) {
			bool fl = 1;
			for (int i = hd, j = 1; j <= m; ++i, ++j) {
				fl &= (c[i] == b[j]);
			}
			if (fl) {
				puts("Yes");
				for (int i = 0; i < n - m; ++i) {
					printf("%d ", f[i]);
				}
				putchar('\n');
				return 1;
			}
			return 0;
		}
		int x = c[tl - 1], y = c[tl];
		tl -= 2;
		c[--hd] = x ^ y;
		f[d] = 2;
		if (dfs(d + 1)) {
			return 1;
		}
		++hd;
		tl += 2;
		c[tl - 1] = x;
		c[tl] = y;
		x = c[hd];
		y = c[hd + 1];
		hd += 2;
		c[++tl] = x ^ y;
		f[d] = 1;
		if (dfs(d + 1)) {
			return 1;
		}
		hd -= 2;
		--tl;
		c[hd] = x;
		c[hd + 1] = y;
		return 0;
	}
	
	void solve() {
		hd = 100;
		tl = 99;
		for (int i = 1; i <= n; ++i) {
			c[++tl] = a[i];
		}
		if (!dfs(0)) {
			puts("No");
		}
	}
}

namespace Sub2 {
	const int P = 400009;
	
	inline int calc(const vector<ll> &a) {
		ull x = 0;
		for (ll y : a) {
			x = x * 13 + y;
		}
		return x % P;
	}
	
	struct HashTable {
		vector<ll> to[P];
		int hd[P], len, nxt[P];
		
		inline void init() {
			for (int i = 1; i <= len; ++i) {
				hd[calc(to[i])] = 0;
				vector<ll>().swap(to[i]);
			}
			len = 0;
		}
		
		inline int get(const vector<ll> &a) {
			int u = calc(a);
			for (int i = hd[u]; i; i = nxt[i]) {
				if (to[i] == a) {
					return -1;
				}
			}
			to[++len] = a;
			nxt[len] = hd[u];
			hd[u] = len;
			return len;
		}
	} mp;
	
	int n;
	pii pre[P];
	vector<int> ans[55];
	
	struct que {
		vector<int> a, b;
		int i;
	} a[55];
	
	void solve() {
		n = read();
		for (int i = 1; i <= n; ++i) {
			int x = read();
			int m = read();
			while (x--) {
				int y = read();
				a[i].a.pb(y);
			}
			while (m--) {
				int y = read();
				a[i].b.pb(y);
			}
			ans[i] = vector<int>{-1};
			a[i].i = i;
		}
		sort(a + 1, a + n + 1, [&](const que &a, const que &b) {
			return a.a.size() < b.a.size();
		});
		for (int i = 1, j = 1; i <= n; i = (++j)) {
			while (j < n && a[j + 1].a.size() == a[i].a.size()) {
				++j;
			}
			mp.init();
			vector<ll> S;
			int len = (int)a[i].a.size();
			for (int k = 0; k < (int)a[i].a.size(); ++k) {
				S.pb(1LL << k);
			}
			int u = mp.get(S);
			queue<int> q;
			q.push(u);
			while (q.size()) {
				int u = q.front();
				q.pop();
				auto &a = mp.to[u];
				if ((int)a.size() == 1 || ((int)a.size() - 1) * 2 < len) {
					continue;
				}
				auto b = a;
				b.erase(b.begin());
				b.erase(b.begin());
				b.pb(a[0] ^ a[1]);
				int v = mp.get(b);
				if (v != -1) {
					pre[v] = pii(u, 1);
					q.push(v);
				}
				b = a;
				b.pop_back();
				b.pop_back();
				b.insert(b.begin(), a[(int)a.size() - 2] ^ a.back());
				v = mp.get(b);
				if (v != -1) {
					pre[v] = pii(u, 2);
					q.push(v);
				}
			}
			for (int k = i; k <= j; ++k) {
				auto &b = a[k].b;
				int id = a[k].i;
				int m = (int)b.size();
				for (int p = 1; p <= mp.len; ++p) {
					if ((int)mp.to[p].size() != m) {
						continue;
					}
					bool fl = 1;
					for (int l = 0; l < m && fl; ++l) {
						ll x = mp.to[p][l];
						int s = 0;
						while (x) {
							s ^= a[k].a[__lg(x)];
							x ^= (1LL << __lg(x));
						}
						fl &= (s == b[l]);
					}
					if (fl) {
						vector<int>().swap(ans[id]);
						int u = p;
						for (int _ = 0; _ < (int)a[k].a.size() - m; ++_) {
							ans[id].pb(pre[u].scd);
							u = pre[u].fst;
						}
						reverse(ans[id].begin(), ans[id].end());
						break;
					}
				}
			}
		}
		for (int i = 1; i <= n; ++i) {
			if (ans[i] == vector<int>{-1}) {
				puts("No");
			} else {
				puts("Yes");
				for (int x : ans[i]) {
					printf("%d ", x);
				}
				putchar('\n');
			}
		}
	}
}

namespace Sub3 {
	bool f[255][255];
	int c[255], d[255];
	
	void solve() {
		for (int i = 1; i <= n; ++i) {
			int tot = 0, p = 0;
			for (int j = i; j <= n; ++j) {
				c[++tot] = a[j];
				if (j == 1) {
					p = tot;
				}
			}
			for (int j = 1; j < i; ++j) {
				c[++tot] = a[j];
				if (j == 1) {
					p = tot;
				}
			}
			for (int j = 1; j <= tot; ++j) {
				d[j] = d[j - 1] ^ c[j];
			}
			if (d[1] != b[1]) {
				continue;
			}
			mems(f, 0);
			f[p][1] = 1;
			for (int j = 1; j <= tot; ++j) {
				for (int k = 1; k < m; ++k) {
					if (!f[j][k]) {
						continue;
					}
					for (int l = 1; j + l <= tot; l += 3) {
						if ((d[j + l] ^ d[j]) == b[k + 1]) {
							f[j + l][k + 1] = 1;
						}
					}
				}
			}
			if (f[tot][m]) {
				puts("Yes");
				for (int _ = 0; _ < n - m; ++_) {
					printf("1 ");
				}
				putchar('\n');
				return;
			}
		}
		puts("No");
	}
}

void solve() {
	n = read();
	m = read();
	for (int i = 1; i <= n; ++i) {
		a[i] = read();
	}
	for (int i = 1; i <= m; ++i) {
		b[i] = read();
	}
	if (n <= 16) {
		Sub1::solve();
		return;
	}
	if (m == 1) {
		int x = 0;
		for (int i = 1; i <= n; ++i) {
			x ^= a[i];
		}
		if (x == b[1]) {
			puts("Yes");
			for (int _ = 0; _ < n - m; ++_) {
				printf("1 ");
			}
			putchar('\n');
		} else {
			puts("No");
		}
		return;
	}
	bool sub3 = 1;
	for (int i = 1; i <= n; ++i) {
		if (i <= 3) {
			sub3 &= (a[i] == 1);
		} else {
			sub3 &= (a[i] % 2 == 0);
		}
	}
	for (int i = 1; i <= m; ++i) {
		if (i <= 3) {
			sub3 &= (b[i] == 1);
		} else {
			sub3 &= (b[i] % 2 == 0);
		}
	}
	if (sub3) {
		Sub3::solve();
		return;
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	test = read();
	if (test == 17 || test == 18 || test == 19) {
		Sub2::solve();
		return 0;
	}
	int T = read();
	while (T--) {
		solve();
	}
	return 0;
}

