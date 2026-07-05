//GZ-020 贵阳市第一中学 刘信果
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5+5;
int c, n, m;
vector<int> g[N], s[N];

bool cmp(int x, int y) {
	sort(s[x].begin(), s[x].end(), cmp);
	sort(s[y].begin(), s[y].end(), cmp);
	int xn = s[x].size(), yn = s[y].size();
	for (int i = 0; i < min(xn, yn); ++i)
		if (cmp(s[x][i], s[y][i])) return 1;
	return xn > yn;
}

void dfs(int u, int fa) {
	for (int v : g[u]) {
		if (v == fa) continue;
		dfs(v, u);
		for (int p : s[v])
			s[u].push_back(p);
		s[u].push_back(v);
	}
}

signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for (int i = 1; i < n; ++i) {
		int u, v; cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> m;
	while (m--) {
		int rt, t, ox, oy, r;
		cin >> rt >> t >> ox >> oy >> r;
		if (c == 5 || c == 6) {
			for (int i = 1; i <= n; ++i)
				s[i].clear();
			dfs(rt, 0);
			int rcnt = 1;
			for (int i = 1; i <= n; ++i) {
				if (i == t) continue;
				if (cmp(i, t)) rcnt++;
			}
			cout << (rcnt <= r) << endl;
		}
	} 
	return 0;
}
