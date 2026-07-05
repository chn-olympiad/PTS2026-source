#include<bits/stdc++.h>
using namespace std;
#define int long long
// ? wobuhuidabaoli ?
const int N = 1e5 + 5;
vector<int> G[N];

int dep[N], father[N][20];

void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1; father[u][0] = fa;
	for(int i = 1; i <= 19; i++)
		father[u][i] = father[father[u][i - 1]][i - 1];
	for(auto v : G[u]) {
		if(v == fa) continue;
		dfs(v, u);
	}
}
int lca(int u, int v) {
	if(dep[u] < dep[v]) swap(u, v);
	for(int i = 19; i >= 0; i--)
		if(dep[father[u][i]] >= dep[v]) u = father[u][i];
	if(u == v) return u;
	for(int i = 19; i >= 0; i--)
		if(father[u][i] != father[v][i])
			u = father[u][i], v = father[v][i];
	return father[u][0];
}
int dis(int u, int v) {
	int ll = lca(u, v);
	return dep[u] + dep[v] - 2 * dep[ll] + 1;
}

void solve() {
	int c; cin >> c;
	int n; cin >> n;
	for(int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		G[u].push_back(v), G[v].push_back(u);
	} dfs(1, 0);
	int m; cin >> m;
	if(c == 1) {
		int rt = 0;
		for(int i = 1; i <= n; i++)
			if(G[i].size() > 1) rt = i;
		for(int i = 1; i <= m; i++) {
			int s, t, r, x, y; cin >> s >> t >> x >> y >> r;
			if(s == t) { cout << 1 << '\n'; }
			else if(s != rt && t != rt) {
				if(x == 0 && y == 1) {
					cout << min(3ll, r) << '\n';
				} else if(x == 0 && y == 0) {
					cout << (r >= 3) << '\n';
				} else if(x == 1 && y == 0) {
					cout << min(3ll, r) << '\n';
				} else {
					cout << min(3ll, r) * 2 + min(2ll, r) * 2 - 1 << '\n';
				}
			} else {
				if(x == 0 && y == 0) {
					cout << (r >= 2) << '\n';
				} else if(x == 1 && y == 0) {
					cout << min(r, 2ll) << '\n';
				} else if(x == 0 && y == 1) {
					cout << min(r, 2ll) << '\n';
				} else {
					cout << min(r, 2ll) * 2 << '\n';
				}
			}
		}
	} else if(c == 2) {
		for(int i = 1; i <= m; i++) {
			int s, t, r, x, y; cin >> s >> t >> x >> y >> r;
			if(x * y == 0) { cout << (x == y ? s == t : 1) << '\n'; }
			else cout << dis(s, t) << '\n';
		}
	} 
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int t = 1;
	// cin >> t;
	while(t--) {
		solve();
	}
	return 0;
}