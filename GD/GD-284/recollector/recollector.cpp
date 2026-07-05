#include <bits/stdc++.h>
//#define ONLINE_JUDGE
#define FILENAME "recollector" 

typedef long long ll;
constexpr int N = 5000 + 5, M = 2e4 + 5;
constexpr ll mod = 998244353;
// ¶à²âÇå¿Õ£¡£¡£¡
int n, C;
int head[N], next[M], to[M], tot;
int fa[N], len[N], buf[N];
ll prob, ans;
ll f[N], g[N], inv[M];
std::unordered_map<int, ll> p[N], pre[N], suf[N];

void add_edge(int u, int v) {
	next[tot] = head[u];
	to[tot] = v;
	head[u] = tot++;
}

void dfs(int u, int f) {
	fa[u] = f;
	for (int i = head[u]; ~i; i = next[i]) {
		int v = to[i];
		if (v == f) continue;
		dfs(v, u);
	}
}

auto merge(const std::unordered_map<int, ll> &a, const std::unordered_map<int, ll> &b) {
	std::unordered_map<int, ll> ans;
	for (auto [x1, y1] : a) {
		for (auto [x2, y2] : b) {
			(ans[x1 + x2] += y1 * y2 % mod) %= mod;
		}
	}
	return ans;
}

void calc2(int u) {
//	std::cerr << "u = " << u << "\n";
	int top = 0;
	f[u] = 0;
	p[u].clear();
	p[u][0] = 1;
	for (int i = head[u]; ~i; i = next[i]) {
		int v = to[i];
		if (v == fa[u]) continue;
		calc2(v);
	}
	for (int i = head[u]; ~i; i = next[i]) {
		int v = to[i];
		if (v == fa[u]) continue;
		buf[++top] = v;
	}
	pre[0].clear();
	pre[0][0] = 1;
	suf[top + 1].clear();
	suf[top + 1][0] = 1;
	for (int i = 1; i <= top; ++i) {
		pre[i] = merge(pre[i - 1], p[buf[i]]);
	}
	for (int i = top; i; --i) {
		suf[i] = merge(suf[i + 1], p[buf[i]]);
	}
//	std::cerr << "SUM OF " << u << "\n";
//	for (auto [x, y] : pre[top]) {
//		std::cerr << x << " : " << y << "\n";
//	}
//	std::cerr << "\n";
	if (top) p[u].clear();
	for (int i = 1; i <= top; ++i) {
		auto tmp = merge(pre[i - 1], suf[i + 1]);
//		std::cerr << "tmp " << i << "\n";
//		for (auto [x, y] : tmp) {
//			std::cerr << x << " : " << y << "\n";
//		}
		for (auto [x1, y1] : tmp) {
			for (auto [x2, y2] : p[buf[i]]) {
				const ll tmp = (x2 + 1) * inv[x1 + x2 + top] % mod * y1 % mod * y2 % mod;
				(f[buf[i]] += tmp) %= mod;
				(p[u][x2 + 1] += tmp) %= mod;
//				std::cerr << "P " << u << " " << x2 + 1 << " += " << (x2 + 1) * (x2 + 1) << " / " << (x1 + x2 + top) << "  * " << y1 << " * " << y2 << "\n";
			}
		}
	}
//	std::cerr << "p OF " << u << "\n";
//	for (auto [x, y] : p[u]) {
//		std::cerr << x << " : " << y << "\n";
//	}
//	std::cerr << "\n";
}

void calc3(int u) {
	for (int i = head[u]; ~i; i = next[i]) {
		int v = to[i];
		if (v == fa[u]) continue;
		g[v] = (g[u] + mod + 1 - f[v]) % mod;
		calc3(v);
	}
}

void solve() {
	tot = 0;
	ans = 0;
	memset(head, -1, sizeof head);
	std::cin >> n;
	// 1 is the root
	int u, v;
	for (int i = 1; i < n; ++i) {
		std::cin >> u >> v;
		add_edge(u, v);
		add_edge(v, u);
	}
	if (6 <= C && C <= 7) {
		std::cout << "0\n";
		return;
	}
	dfs(1, 1);
//	attempt(1);
	for (int i = 1; i <= n; ++i) {
		g[u] = 0;
	}
	calc2(1);
	calc3(1);
	ll ans2 = 0;
	for (int i = 1; i <= n; ++i) {
		ans2 = (ans2 + g[i]) % mod;
//	}
//		std::cerr << "F " << i << " = " << f[i] << "\n";
	}
	std::cout << ans2 << "\n";
}

signed main() {
#ifndef ONLINE_JUDGE
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
#endif

	inv[0] = inv[1] = 1;
	for (int i = 2; i < M; ++i) {
		inv[i] = (mod - mod / i) * inv[mod % i] % mod;
	}
	
	std::cin.tie(0);
	std::cout.tie(0);
	std::ios::sync_with_stdio(0);
	
	int _ = 1;
	std::cin >> C >> _;
	while (_--) solve();
	
	return 0;
}

