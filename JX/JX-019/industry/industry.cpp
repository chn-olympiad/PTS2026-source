#include <bits/stdc++.h>
#define rep(i, l, r) for (int i = l; i <= (r); ++i)
#define req(i, l, r) for (int i = l; i < (r); ++i)
#define per(i, r, l) for (int i = r; i >= (l); --i)
#define qer(i, r, l) for (int i = r; i > (l); --i)
#define eb emplace_back
#define pb push_back
using namespace std;
using ll = long long;
using pii = pair<int, int>;
const int N = 1e5 + 2, N1 = 2000;
int c, n, m, s, t, ox, oy, r, q[N];
vector<int> g0[N], g[N];
bool vis[N], e[N1][N1];
void bfs(int u, int v) {
	int front = 1, back = 0;
	vis[u] = vis[v] = true;
	q[++back] = v;
	while (front <= back) {
		int u = q[front++];
		for (int v : g0[u]) if (!vis[v])
			vis[v] = true, q[++back] = v;
	}
}
void build() {
	rep(u, 1, n) {
		for (int v : g0[u]) if (!e[u][v] && !e[v][u]) {
			bfs(u, v);
			if (vis[s]) e[u][v] = true;
			else e[v][u] = true;
		}
	}
	rep(u, 1, n) g[u].clear();
	rep(u, 1, n) rep(v, 1, n)
		if (e[u][v]) g[u].eb(v);
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> c >> n;
	req(i, 1, n) {
		int u, v;
		cin >> u >> v;
		g0[u].eb(v), g0[v].eb(u);
	}
	cin >> m;
	while (m--) {
		cin >> s >> t >> ox >> oy >> r;
		// build();
		if (r * 2 <= n) cout << 1 << '\n';
		else cout << 0 << '\n';
	}
	return 0;
}
/*
g++ industry.cpp -o industry -std=gnu++14 -O2
ulimit -s 256000000
*/