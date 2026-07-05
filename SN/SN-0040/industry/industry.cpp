#include <iostream>
#include <queue>
using namespace std;

const int N = 1e5 + 10;

int c, n, m, s, t, ox, oy, r, dp[N], cnt, head[N << 2], tot;
long long ans;
bool vis[N], rk[N];

struct Edge{int nxt, to;}e[N << 2];

deque<int> tree, tree1;

void add(int u, int v) {
	e[++tot].nxt = head[u];
	e[tot].to = v;
	head[u] = tot;
}

void dfs1(int u, int num) {
	if (vis[u]) return;
	vis[u] = 1;
	if (dp[u] > dp[num] && ! rk[dp[u]]) cnt++, rk[dp[u]] = 1;
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		dfs1(v, num);
	}
}

void dfs2(int u) {
	if (vis[u]) return;
	vis[u] = 1;
	for (int i = head[u]; i; i = e[i].nxt) {
		int v = e[i].to;
		dfs2(v);
		dp[u] += dp[v];
	}
	if (dp[u] == 0) dp[u]++;
}

void dfs3(int u, int v, deque<int> q) {
	if (vis[u]) return;
	vis[u] = 1;
	q.push_back(u);
	if (u == v) {
		tree = q;
		return;
	}
	for (int i = head[u]; i; i = e[i].nxt) {
		int w = e[i].to;
		dfs3(w, v, q);
	}
}

signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> n;
	for (int i = 1; i < n; ++i) {
		int u, v;
		cin >> u >> v;
		add(u, v);
		add(v, u);
	}
	cin >> m;
	while (m--) {
		cin >> s >> t >> ox >> oy >> r;
		if (ox == 1 || oy == 1) {
			tree.clear();
			for (int i = 1; i <= n; ++i) vis[i] = 0;
			dfs3(s, t, tree);
		}
		if (ox == 0 && oy == 0) {
			cnt = 0;
			for (int i = 1; i <= n; ++i) vis[i] = 0, dp[i] = 0;
			dfs2(s);
			for (int i = 1; i <= n; ++i) vis[i] = rk[i] = 0;
			dfs1(s, t);
			if (cnt < r) cout << 1 << '\n';
			else cout << 0 << '\n';
		} else if (ox == 0 && oy == 1) {
			ans = 0;
			for (int i = 1; i <= n; ++i) vis[i] = 0, dp[i] = 0;
			dfs2(s);
			while (! tree.empty()) {
				cnt = 0;
				for (int i = 1; i <= n; ++i) vis[i] = rk[i] = 0;
				dfs1(s, tree.front());
				if (cnt < r) ans++;
				tree.pop_front();
			}
			cout << ans << '\n';
		} else if (ox == 1 && oy == 0) {
			ans = 0;
			while (! tree.empty()) {
				for (int i = 1; i <= n; ++i) vis[i] = 0, dp[i] = 0;
				dfs2(tree.front());
				cnt = 0;
				for (int i = 1; i <= n; ++i) vis[i] = rk[i] = 0;
				dfs1(tree.front(), t);
				if (cnt < r) ans++;
				tree.pop_front();
			}
			cout << ans << '\n';
		} else {
			ans = 0;
			tree1 = tree;
			while (! tree.empty()) {
				for (int i = 1; i <= n; ++i) vis[i] = 0, dp[i] = 0;
				dfs2(tree.front());
				while (! tree1.empty()) {
					cnt = 0;
					for (int i = 1; i <= n; ++i) vis[i] = rk[i] = 0;
					dfs1(tree.front(), tree1.front());
					if (cnt < r) ans++;
					tree1.pop_front();
				}
				tree.pop_front();
			}
			cout << ans << '\n';
		}
	}
}
