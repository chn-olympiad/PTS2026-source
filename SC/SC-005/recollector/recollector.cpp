#include <bits/stdc++.h>
using namespace std;
#define rep(i, x, y) for (int i = (x); i <= y; i++)
#define per(i, x, y) for (int i = (x); i >= y; i--)
//#define int long long
int read() {
	char c = getchar(); int s = 0, f = 1;
	while (!isdigit(c)) { if (c == '-') f = -1; c = getchar(); }
	while (isdigit(c)) s = s * 10 + (c ^ 48), c = getchar();
	return s * f;
}
constexpr int N = 5005, mod = 998244353;
int n, f[N][N], g[N][N], sz[N], inv[N], ans;
vector<int> e[N], vec[N];
void dfs(int u, int fa) {
	sz[u] = 1;
	int siz = 0, ssum = 0;
	for (auto v : e[u]) if (v ^ fa) {
		dfs(v, u);
		sz[u] += sz[v];
		ssum += vec[v].back();
		siz++;
	}
	for (auto v : e[u]) if (v ^ fa) {
		int oswm = ssum - vec[v].back();
		rep (i, 1, oswm) g[u][i] = 0; g[u][0] = 1;
		int sum = 0, lst = 0, llst = 0;
		for (auto to : e[u]) if (to != v && to != fa) {
			sum += vec[to].back(); llst = sum;
			per (i, sum, lst) {
				g[u][i] = 0;
				for (auto j : vec[to]) {
					if (j > i) break; if (!g[u][i - j]) continue;
					(g[u][i] += 1ll * g[u][i - j] * f[to][j] % mod) %= mod;
				}
				if (g[u][i] != 0) llst = i;
			}
			lst = llst;
			g[u][0] = 0;
		}
//		cout << u << ' ' << v << '\n';
//		rep (j, 1, sum) cout << g[u][j] << ' '; cout << '\n';
		rep (j, lst, sum) {
			if (!g[u][j]) continue;
			for (auto i : vec[v]) {
				int x = 1ll * f[v][i] * g[u][j] % mod * inv[i + j] % mod * i % mod;
				(f[u][i + 1] += x) %= mod;
				(ans += 1ll * x * (sz[u] - sz[v] - 1) % mod) %= mod;
			}
		}
	}
	if (siz == 0) f[u][1] = 1;
	rep (i, 1, sz[u]) if (f[u][i] != 0) vec[u].push_back(i);
}
void sol() {
	n = read(); ans = 0;
	rep (i, 1, n) e[i].clear(), vec[i].clear();
	memset(f, 0, sizeof f);
	rep (i, 1, n - 1) {
		int u = read(), v = read();
		e[u].push_back(v), e[v].push_back(u);
	} 
	dfs(1, 0);
	cout << ans << '\n';
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	inv[1] = 1;
	rep (i, 2, N - 1) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
	int h = read(), T = read();
	while (T--) sol();
	return 0;
}