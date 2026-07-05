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

const int maxn = 200100;

int n, m, test;
vector<int> G[maxn];

struct que {
	int x, y, ox, oy, r;
} a[maxn];

namespace Sub1 {
	int rt;
	
	inline vector<int> path(int u, int v) {
		if (u == v) {
			return vector<int>{u};
		}
		if (u == rt || v == rt) {
			return vector<int>{u, v};
		}
		return vector<int>{u, rt, v};
	}
	
	void solve() {
		int mx = 0;
		for (int i = 1; i <= n; ++i) {
			if ((int)G[i].size() > mx) {
				mx = (int)G[i].size();
				rt = i;
			}
		}
		for (int i = 1; i <= m; ++i) {
			int x = a[i].x, y = a[i].y, ox = a[i].ox, oy = a[i].oy, r = a[i].r;
			auto A = (ox ? path(x, y) : vector<int>{x}), B = (oy ? path(x, y) : vector<int>{y});
			int cnt = 0;
			for (int u : A) {
				for (int v : B) {
					int w = 0;
					if (u == rt) {
						w = (v == rt ? 1 : 2);
					} else {
						w = (u == v ? 1 : (v == rt ? 2 : 3));
					}
					cnt += (w <= r);
				}
			}
			printf("%d\n", cnt);
		}
	}
}

namespace Sub2 {
	const int logn = 18;
	
	int st[logn][maxn >> 1], dep[maxn], dfn[maxn], tim;
	
	inline int get(int i, int j) {
		return dfn[i] < dfn[j] ? i : j;
	}
	
	inline int qlca(int x, int y) {
		if (x == y) {
			return x;
		}
		x = dfn[x];
		y = dfn[y];
		if (x > y) {
			swap(x, y);
		}
		++x;
		int k = __lg(y - x + 1);
		return get(st[k][x], st[k][y - (1 << k) + 1]);
	}
	
	inline int qdis(int x, int y) {
		return dep[x] + dep[y] - dep[qlca(x, y)] * 2;
	}
	
	void dfs(int u, int t) {
		dfn[u] = ++tim;
		st[0][tim] = t;
		dep[u] = dep[t] + 1;
		for (int v : G[u]) {
			if (v == t) {
				continue;
			}
			dfs(v, u);
		}
	}
	
	void solve() {
		dfs(1, 0);
		for (int j = 1; (1 << j) <= n; ++j) {
			for (int i = 1; i + (1 << j) - 1 <= n; ++i) {
				st[j][i] = get(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
			}
		}
		for (int i = 1; i <= m; ++i) {
			int x = a[i].x, y = a[i].y, ox = a[i].ox, oy = a[i].oy;
			if (ox && oy) {
				printf("%d\n", qdis(x, y) + 1);
			} else if (ox || oy) {
				puts("1");
			} else {
				puts(x == y ? "1" : "0");
			}
		}
	}
}

int fa[maxn], b[maxn], c[maxn], nt, deg[maxn], de[maxn], dfn[maxn], ed[maxn], tim, dep[maxn];
vector<int> A[maxn], B[maxn];

void dfs(int u, int t) {
	fa[u] = t;
	dfn[u] = ++tim;
	for (int v : G[u]) {
		if (v == t) {
			continue;
		}
		dep[v] = dep[u] + 1;
		dfs(v, u);
	}
	ed[u] = tim;
}

namespace Sub3 {
	const int logn = 18;
	
	int anc[logn][maxn >> 1], ans[maxn];
	vector<int> vq[maxn];
		
	inline int jump(int x, int k) {
		for (int i = logn - 1; ~i; --i) {
			if (k & (1 << i)) {
				x = anc[i][x];
			}
		}
		return x;
	}
	
	namespace BIT {
		int c[maxn];
		
		inline void update(int x, int d) {
			for (int i = x; i; i -= (i & (-i))) {
				c[i] += d;
			}
		}
		
		inline int query(int x) {
			int res = 0;
			for (int i = x; i <= nt; i += (i & (-i))) {
				res += c[i];
			}
			return res;
		}
	}
	
	void dfs(int u, int t) {
		for (int i : vq[u]) {
			int x = a[i].x, y = a[i].y, r = a[i].r;
			int w = 0, cnt = 2;
			if (dfn[y] <= dfn[x] && dfn[x] <= ed[y]) {
				w = c[jump(x, dep[x] - dep[y] - 1)];
			} else {
				w = b[y];
			}
			cnt += BIT::query(w + 1);
			ans[i] = (cnt <= r);
		}
		for (int v : G[u]) {
			if (v == t) {
				continue;
			}
			BIT::update(b[v], -1);
			BIT::update(c[v], 1);
			dfs(v, u);
			BIT::update(c[v], -1);
			BIT::update(b[v], 1);
		}
	}
	
	void solve() {
		for (int i = 1; i <= n; ++i) {
			anc[0][i] = fa[i];
		}
		for (int j = 1; j < logn; ++j) {
			for (int i = 1; i <= n; ++i) {
				anc[j][i] = anc[j - 1][anc[j - 1][i]];
			}
		}
		for (int i = 1; i <= m; ++i) {
			int x = a[i].x, y = a[i].y;
			if (x == y) {
				ans[i] = 1;
				continue;
			}
			vq[x].pb(i);
		}
		for (int i = 2; i <= n; ++i) {
			BIT::update(b[i], 1);
		}
		dfs(1, 0);
		for (int i = 1; i <= m; ++i) {
			printf("%d\n", ans[i]);
		}
	}
}

namespace Sub4 {
	const int logn = 18;
	
	int anc[logn][maxn >> 1], ans[maxn], st[logn][maxn >> 1];
	vector<int> vq[maxn];
	
	inline int get(int i, int j) {
		return dfn[i] < dfn[j] ? i : j;
	}
	
	inline int qlca(int x, int y) {
		if (x == y) {
			return x;
		}
		x = dfn[x];
		y = dfn[y];
		if (x > y) {
			swap(x, y);
		}
		++x;
		int k = __lg(y - x + 1);
		return get(st[k][x], st[k][y - (1 << k) + 1]);
	}
	
	inline int jump(int x, int k) {
		for (int i = logn - 1; ~i; --i) {
			if (k & (1 << i)) {
				x = anc[i][x];
			}
		}
		return x;
	}
	
	inline int qdis(int x, int y) {
		return dep[x] + dep[y] - dep[qlca(x, y)] * 2;
	}
	
	inline int kth(int x, int y, int k) {
		int z = qlca(x, y);
		if (k <= dep[x] - dep[z]) {
			return jump(x, k);
		} else {
			return jump(y, dep[x] + dep[y] - dep[z] * 2 - k);
		}
	}
	
	namespace BIT {
		int c[maxn];
		
		inline void update(int x, int d) {
			for (int i = x; i; i -= (i & (-i))) {
				c[i] += d;
			}
		}
		
		inline int query(int x) {
			int res = 0;
			for (int i = x; i <= nt; i += (i & (-i))) {
				res += c[i];
			}
			return res;
		}
	}
	
	inline bool check(int x, int y, int r) {
		if (x == y) {
			return 1;
		}
		int w = 0, cnt = 2;
		if (dfn[y] <= dfn[x] && dfn[x] <= ed[y]) {
			w = c[jump(x, dep[x] - dep[y] - 1)];
		} else {
			w = b[y];
		}
		cnt += BIT::query(w + 1);
		return cnt <= r;
	}
	
	void dfs(int u, int t) {
		for (int i : vq[u]) {
			int x = a[i].x, y = a[i].y;
			int ds = qdis(x, y);
			int l = 0, r = ds, p = -1;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (check(x, kth(x, y, mid), a[i].r)) {
					p = mid;
					l = mid + 1;
				} else {
					r = mid - 1;
				}
			}
			ans[i] = p + 1;
		}
		for (int v : G[u]) {
			if (v == t) {
				continue;
			}
			BIT::update(b[v], -1);
			BIT::update(c[v], 1);
			dfs(v, u);
			BIT::update(c[v], -1);
			BIT::update(b[v], 1);
		}
	}
	
	void solve() {
		for (int i = 1; i <= n; ++i) {
			anc[0][i] = fa[i];
			st[0][dfn[i]] = fa[i];
		}
		for (int j = 1; j < logn; ++j) {
			for (int i = 1; i <= n; ++i) {
				anc[j][i] = anc[j - 1][anc[j - 1][i]];
			}
		}
		for (int j = 1; (1 << j) <= n; ++j) {
			for (int i = 1; i + (1 << j) - 1 <= n; ++i) {
				st[j][i] = get(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
			}
		}
		for (int i = 1; i <= m; ++i) {
			vq[a[i].x].pb(i);
		}
		for (int i = 2; i <= n; ++i) {
			BIT::update(b[i], 1);
		}
		dfs(1, 0);
		for (int i = 1; i <= m; ++i) {
			printf("%d\n", ans[i]);
		}
	}
}

void solve() {
	test = read();
	n = read();
	for (int _ = 1; _ < n; ++_) {
		int u = read();
		int v = read();
		G[u].pb(v);
		G[v].pb(u);
	}
	m = read();
	for (int i = 1; i <= m; ++i) {
		a[i].x = read();
		a[i].y = read();
		a[i].ox = read();
		a[i].oy = read();
		a[i].r = read();
	}
	if (test == 1) {
		Sub1::solve();
		return;
	}
	bool sub2 = 1;
	for (int i = 1; i <= m; ++i) {
		sub2 &= (a[i].r == 1);
	}
	if (sub2) {
		Sub2::solve();
		return;
	}
	dfs(1, 0);
	nt = 0;
	priority_queue<pair<vector<int>, int>, vector<pair<vector<int>, int>>, greater<pair<vector<int>, int>>> pq;
	for (int i = 1; i <= n; ++i) {
		deg[i] = (int)G[i].size() - (i > 1);
		if (!deg[i]) {
			pq.emplace(vector<int>{}, i);
		}
	}
	for (int i = 2; i <= n; ++i) {
		de[i] = (int)G[fa[i]].size() - 1;
		if (!de[i]) {
			pq.emplace(vector<int>{}, -i);
		}
	}
	vector<int> lst = {-1};
	int lstr = 0;
	while (pq.size()) {
		auto S = pq.top().fst;
		int u = pq.top().scd;
		pq.pop();
		++nt;
		if (u > 0) {
			if (S == lst) {
				b[u] = lstr;
			} else {
				b[u] = lstr = nt;
			}
			lst = S;
			if (u > 1) {
				int v = fa[u];
				A[v].pb(b[u]);
				if (!(--deg[v])) {
					sort(A[v].begin(), A[v].end(), greater<>());
					pq.emplace(A[v], v);
				}
				for (int w : G[v]) {
					if (w == fa[v] || w == u) {
						continue;
					}
					B[w].pb(b[u]);
					if (!(--de[w])) {
						sort(B[w].begin(), B[w].end(), greater<>());
						pq.emplace(B[w], -w);
					}
				}
			}
		} else {
			u = -u;
			if (S == lst) {
				c[u] = lstr;
			} else {
				c[u] = lstr = nt;
			}
			lst = S;
			for (int v : G[u]) {
				if (v == fa[u]) {
					continue;
				}
				B[v].pb(c[u]);
				if (!(--de[v])) {
					sort(B[v].begin(), B[v].end(), greater<>());
					pq.emplace(B[v], -v);
				}
			}
		}
	}
	bool sub3 = 1;
	for (int i = 1; i <= m; ++i) {
		sub3 &= (!a[i].ox && !a[i].oy);
	}
	if (sub3) {
		Sub3::solve();
		return;
	}
	bool sub4 = 1;
	for (int i = 1; i <= m; ++i) {
		sub4 &= (!a[i].ox && a[i].oy);
	}
	if (sub4) {
		Sub4::solve();
		return;
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int T = 1;
//	scanf("%d", &T);
	while (T--) {
		solve();
	}
	return 0;
}

