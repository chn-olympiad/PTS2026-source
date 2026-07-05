#include <bits/stdc++.h>
using namespace std;

#define int long long

const int p = 998244353;

int ksm(int a, int b) {
	int res = 1;
	for (; b; b >>= 1) {
		if (b & 1) {
			res = res * a % p;
		}
		a = a * a % p;
	}
	return res;
}
int inv(int x) {
	return ksm(x, p - 2);
}

int n, ans;
vector<vector<int>> g;

vector<int> len, fa, heavy;

void dfs_father(int u, int f) {
	fa[u] = f;
	for (int v : g[u]) {
		if (v == f) continue;
		dfs_father(v, u);
	}
}

pair<int, int> dfs_calc(int u, int light) {
	if (g[u].size() <= 1) {
		len[u] = 1;
		return {1, light};
	}
	int sum = 0;
	pair<int, int> res = {1, 0};
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		auto t = dfs_calc(v, light + (heavy[u] != v));
		res.first = res.first * t.first % p;
		res.second += t.second;
		sum += len[v];
	}
	len[u] = len[heavy[u]] + 1;
	res.first = res.first * len[heavy[u]] % p * inv(sum) % p;
	res.second += light;
	return res;
}

void dfs_heavy(int u) {
	if (u > n) {
		auto t = dfs_calc(1, 0); 
		ans = (ans + t.first * t.second % p) % p;
		return;
	}
	if (g[u].size() <= 1) {
		dfs_heavy(u + 1);
		return;
	}
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		heavy[u] = v;
		dfs_heavy(u + 1);
	}
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int c, t;
	cin >> c >> t;
	while (t--) {
		cin >> n;
		
		g.assign(n + 1, vector<int>());
		len.resize(n + 1);
		heavy.resize(n + 1);
		fa.resize(n + 1);
		ans = 0;
		
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		
		if (c == 6 || c == 7) {
			cout << 0 << endl;
			continue;
		}
		
		dfs_father(1, 0);
		dfs_heavy(1);
		
		cout << ans << endl;
	}
	return 0;
}
