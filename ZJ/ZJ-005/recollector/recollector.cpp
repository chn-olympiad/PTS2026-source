#include <bits/stdc++.h>
using namespace std;
const int N = 5e3 + 10;
using ll = long long;
const ll P = 998244353;
inline ll qpw(ll x, int y) {
	ll ans = 1;
	while (y) {
		if (y & 1) ans = ans * x % P;
		x = x * x % P, y >>= 1;
	}
	return ans;
}
vector<int> vec[N];
int n, fa[N], siz[N];
ll f[N][N], t[N], inv[N], g[N], et[N];
inline void mer(int u, int v) {
	memset(g, 0, sizeof(g[0]) * (siz[u] + siz[v] + 1));
	for (int i = 0; i <= siz[u]; i++)
		if (t[i])
			for (int j = 0; j <= siz[v]; j++)
				if (f[v][j]) g[i + j] = (g[i + j] + t[i] * f[v][j]) % P;
	siz[u] += siz[v];
	memcpy(t, g, sizeof(t[0]) * (siz[u] + 1));
}
ll ans;
inline void del(int v) {
	memcpy(et, t, sizeof(et));
	memset(g, 0, sizeof(g));
	int len = 0;
	for (int i = 1; i <= siz[v]; i++)
		if (f[v][i]) len = i;
	ll c = qpw(f[v][len], P - 2);
	for (int i = n; i >= 0; i--)
		if (et[i]) {
			ll rep = et[i] * c % P;
			g[i - len] = rep;
			rep = P - rep;
			for (int j = 0; j <= len; j++) et[i - j] = (et[i - j] + f[v][len - j] * rep) % P;
			assert(!et[i]);
		}

}
void dfs(int u) {
	siz[u] = 1;
	int cnt = 0;
	for (int v : vec[u])
		if (v != fa[u]) fa[v] = u, dfs(v), ++cnt;
	memset(t, 0, sizeof(t)), t[0] = 1;
	for (int v : vec[u]) if (v != fa[u]) mer(u, v);
	if (!cnt) {
		f[u][1] = 1;
		return;
	}
	for (int v : vec[u]) if (v != fa[u]) {
		del(v);
		for (int i = 0; i <= siz[u] - siz[v]; i++)
			if (g[i])
				for (int j = 0; j <= siz[v]; j++) if (f[v][j]) {
					ll re = f[v][j] * g[i] % P * j % P * inv[i + j] % P;
					if (f[v][j]) f[u][j + 1] = (f[u][j + 1] + re) % P, ans = (ans + re * (siz[u] - siz[v] - 1)) % P;
				}
	}
}
inline void work() {
	ans = 0;
	cin >> n;
	for (int i = 0; i <= n; i++) inv[i] = qpw(i, P - 2);
	for (int i = 1; i <= n; i++) vec[i].clear(), memset(f[i], 0, sizeof(f[i]));
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v, vec[u].push_back(v), vec[v].push_back(u);
	}
	dfs(1);
	cout << ans << '\n';
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	int c, T;
	cin >> c >> T;
	while (T--) work();
	// cerr << double(clock()) / CLOCKS_PER_SEC << endl;
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/