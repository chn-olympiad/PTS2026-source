#include <bits/stdc++.h>

using namespace std;

#define int long long

const int N = 1e5 + 10;

int n, m, dep[N], a[N], b[N], cnt, f[19][N];
int deg[N], sz[N], s[N], sum[N], dp[N];
vector<int> e[N];

struct qrys {
	int s, t;
	int op, op1, r;
} q[N];

void dfs(int u, int fa)
{
	dep[u] = dep[f[0][u] = fa] + 1;
	for (auto v : e[u]) {
		if (v == fa) continue;
		dfs(v, u);
	}
}

int LCA(int x, int y)
{
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = 18; i >= 0; i--)
		if (dep[f[i][x]] >= dep[y]) x = f[i][x];
	if (x == y) return x;
	for (int i = 18; i >= 0; i--)
		if (f[i][x] != f[i][y]) x = f[i][x], y = f[i][y];
	return f[0][x];
}

void getpath(int u, int v)
{
	cnt = 0;
	while (u != v) {
		if (dep[u] >= dep[v]) a[++cnt] = u, u = f[0][u];
		else a[++cnt] = v, v = f[0][v];
	}
	a[++cnt] = u;
}

void dfs1(int u, int fa)
{
	if (e[u].size() == 1 && fa != 0) {
		sz[u] = 0, s[u] = 1;
		return;
	}
	for (auto v : e[u]) {
		if (v == fa) continue;
		dfs1(v, u);
		sz[u] += s[v];
		s[u] += s[v];
	}
	s[u] += sz[u];
}

void dfs2(int u, int fa)
{
	sz[u] = 1;
	dp[u] = dp[fa] + 1;
	for (auto v : e[u]) {
		if (v == fa) continue;
		dfs2(v, u);
		sz[u] += sz[v];
		sum[u] += sum[v];
	}
	sum[u] += dp[u];
}

signed main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin.tie(0)->ios::sync_with_stdio(false);
	int _; cin >> _ >> n;
	for (int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		e[u].push_back(v), e[v].push_back(u);
		deg[u]++, deg[v]++;
	} 
	cin >> m;
	for (int i = 1; i <= m; i++) {
		int s, t, op, op1, r;
		cin >> s >> t >> op >> op1 >> r;
		q[i] = { s, t, op, op1, r };
	}
	dfs(1, 0);
	
	for (int j = 1; j <= 18; j++)
		for (int i = 1; i <= n; i++)
			f[j][i] = f[j - 1][f[j - 1][i]];
	
	if (_ == 1) {
		int k = 0;
		for (int i = 1; i <= n; i++)
			if (deg[i] == n - 1) k = i;
		// 菊花 树高只有 3 直接暴力
		for (int i = 1; i <= m; i++) {
			getpath(q[i].s, q[i].t);
			
			int cnt1 = cnt;
			
			if (q[i].op1) for (int i = 1; i <= cnt; i++) b[i] = a[i];
			else b[1] = q[i].t, cnt1 = 1;
			
			if (!q[i].op) cnt = 1, a[1] = q[i].s;
			
			int ans = 0;
			for (int i1 = 1; i1 <= cnt; i1++)
				for (int i2 = 1; i2 <= cnt1; i2++) {
					int x = a[i1], y = b[i2];
					int f = 0;
					if (x == k) f = (y == k ? 1 : 2);
					else {
						if (x == y) f = 1;
						else if (y == k) f = 2;
						else f = 3;
					}
					ans += (f <= q[i].r);
				}
			cout << ans << "\n";
		}
	}
	if (_ == 2) {
		for (int i = 1; i <= m; i++) {
			int ans = 1;
			if (q[i].op && q[i].op1) {
				int g = LCA(q[i].s, q[i].t);
				ans = dep[q[i].s] + dep[q[i].t] - dep[g] - dep[f[0][g]];
			}
			if (!q[i].op && !q[i].op1) ans = (q[i].s == q[i].t);
			cout << ans << "\n";
		}
	}
	if (5 <= _ && _ <= 6) {
		// 确实是对的，但是会爆 long long 所以只能过 n 小的 
		// 好像也并不是很对  
		for (int i = 1; i <= m; i++) {
			for (int j = 1; j <= n; j++) sz[j] = s[j] = 0;
			dfs1(q[i].s, 0);
			int f = 1;
			for (int j = 1; j <= n; j++) {
				if (sz[j] > sz[q[i].t]) f++;
			}
			cout << (f <= q[i].r) << "\n";
		}
	}
	if (7 <= _ && _ <= 8) {
		for (int i = 1; i <= m; i++) {
			for (int j = 1; j <= n; j++) sz[j] = sum[j] = 0;
			dfs2(q[i].s, 0);
			int f = 1;
			for (int j = 1; j <= n; j++) {
				if (sum[j] - sz[j] * dp[j] > sum[q[i].t] - sz[q[i].t] * dp[q[i].t]) f++;
			}
			cout << (f <= q[i].r) << "\n";
		}
	}
	return 0;
}



