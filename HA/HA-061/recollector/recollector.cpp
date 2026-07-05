#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 5000 + 5, mod = 998244353;

int n, m, k, q, t, c;
vector<int> g[maxn];
int fa[maxn], son[maxn], len[maxn], e[maxn];
bool leaf[maxn];
ll ans, p, sum, inv[maxn];

void dfs(int u) {
	leaf[u] = 1;
	for (int v : g[u]) {
		if (v != fa[u]) {
			leaf[u] = 0;
			fa[v] = u;
			dfs(v);
		}
	}
}

void dfs1(int u) {
	if (leaf[u]) {
		len[u] = 1;
		return;
	}
	ll tot = 0;
	for (int v : g[u]) {
		if (v != fa[u]) {
			e[v] = e[u] + (v != son[u]);
			sum += e[v];
			dfs1(v);
			tot += len[v];
		}
	}
	p = p * len[son[u]] % mod * inv[tot] % mod;
	len[u] = len[son[u]] + 1;
}

void work(int i) {
	if (i > n) {
		p = 1; sum = 0;
		dfs1(1);
		ans = (ans + sum * p) % mod;
		return;
	}
	if (leaf[i]) {
		son[i] = 0;
		work(i + 1);
		return;
	}
	for (int j : g[i]) {
		if (j == fa[i]) continue;
		son[i] = j;
		work(i + 1);
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	
	cin >> c >> t;
	inv[1] = 1;
	for (int i = 2; i <= 5000; ++i) inv[i] = (mod - mod / i) * inv[mod % i] % mod; 
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n; ++i) g[i].clear();
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		ans = 0;
		dfs(1);
		work(1); 
		cout << ans << '\n';
	}
	
	cout.flush();
	fclose(stdin); fclose(stdout);
	return 0;
}
// 12:20 end
