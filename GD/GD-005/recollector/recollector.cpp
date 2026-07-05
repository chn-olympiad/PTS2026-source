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

const int maxn = 5050;
const int mod = 998244353;

inline void fix(int &x) {
	x += ((x >> 31) & mod);
}

int n, len[maxn], inv[maxn], sz[maxn];
vector<int> G[maxn];

struct node {
	int x, y;
	node(int _x = 0, int _y = 0) : x(_x), y(_y) {}
} f[maxn][maxn], pre[maxn][maxn], suf[maxn][maxn];

inline node operator + (const node &a, const node &b) {
	return node(a.x + b.x < mod ? a.x + b.x : a.x + b.x - mod, a.y + b.y < mod ? a.y + b.y : a.y + b.y - mod);
}

inline node operator + (const node &a, const int &b) {
	return node(a.x, (a.y + 1ULL * a.x * b) % mod);
}

inline node operator * (const node &a, const node &b) {
	return node(1ULL * a.x * b.x % mod, (1ULL * a.x * b.y + 1ULL * a.y * b.x) % mod);
}

inline node operator * (const node &a, const int &b) {
	return node(1ULL * a.x * b % mod, 1ULL * a.y * b % mod);
}

void dfs(int u, int fa) {
	len[u] = sz[u] = 1;
	int s = 0;
	vector<int> son;
	for (int v : G[u]) {
		if (v == fa) {
			continue;
		}
		son.pb(v);
		dfs(v, u);
		sz[u] += sz[v];
		len[u] = max(len[u], len[v] + 1);
		s += len[v];
	}
	if (son.empty()) {
		f[u][1] = node(1, 0);
		return;
	}
	int m = (int)son.size();
	son.insert(son.begin(), 0);
	for (int i = 0; i <= m + 1; ++i) {
		for (int j = 0; j <= s + 1; ++j) {
			pre[i][j].x = pre[i][j].y = suf[i][j].x = suf[i][j].y = 0;
		}
	}
	pre[0][0].x = 1;
	s = 0;
	for (int i = 1; i <= m; ++i) {
		int v = son[i];
		for (int j = 0; j <= s; ++j) {
			node &w = pre[i - 1][j];
			for (int k = 1; k <= len[v]; ++k) {
				pre[i][j + k] = pre[i][j + k] + w * (f[v][k] + sz[v]);
			}
		}
		s += len[v];
	}
	for (int i = 1; i <= s; ++i) {
		suf[m + 1][i].x = inv[i];
	}
	for (int i = m; i; --i) {
		int v = son[i];
		for (int j = 1; j <= s; ++j) {
			node &w = suf[i + 1][j];
			for (int k = min(j, len[v]); j - k <= s - len[v] && k >= 1; --k) {
				f[u][k + 1] = f[u][k + 1] + w * k * f[v][k] * pre[i - 1][j - k];
				suf[i][j - k] = suf[i][j - k] + w * (f[v][k] + sz[v]);
			}
		}
		s -= len[v];
	}
}

void solve() {
	n = read();
	for (int i = 1; i <= n; ++i) {
		vector<int>().swap(G[i]);
		for (int j = 0; j <= n + 1; ++j) {
			f[i][j].x = f[i][j].y = 0;
		}
	}
	inv[1] = 1;
	for (int i = 2; i <= n + 1; ++i) {
		inv[i] = 1ULL * (mod - mod / i) * inv[mod % i] % mod;
	}
	for (int _ = 1; _ < n; ++_) {
		int u = read();
		int v = read();
		G[u].pb(v);
		G[v].pb(u);
	}
	dfs(1, -1);
	int ans = 0;
	for (int i = 1; i <= n; ++i) {
		fix(ans += f[1][i].y - mod);
	}
	printf("%d\n", ans);
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int T = 1;
	read();
	T = read();
	while (T--) {
		solve();
	}
	return 0;
}

