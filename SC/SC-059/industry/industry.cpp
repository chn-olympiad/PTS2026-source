#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int tc, n, m, deg[N];
vector<int> e[N];

int rk[2005][2005];

vector<int> vec[N];
int get[2005][2005];

int cmp(int i, int j) {
	int mn = (int)min(vec[i].size(), vec[j].size());
	sort(vec[i].begin(), vec[i].end(), [&](int a, int b) {
		return cmp(a, b) > 0;
	});
	sort(vec[j].begin(), vec[j].end(), [&](int a, int b) {
		return cmp(a, b) > 0;
	});
	for (int k = 0; k < mn; k ++) {
		int now = cmp(vec[i][k], vec[j][k]);
		if (now != 0) return now;
	}
	if (vec[i].size() < vec[j].size()) return -1;
	if (vec[i].size() > vec[j].size()) return 1;
	return 0;
}

int fa[N];
void dfs(int u, int f) {
	fa[u] = f;
	int now = f;
	while (now != 0) {
		vec[now].push_back(u);
		now = fa[now];
	}
	for (int v : e[u]) if (v ^ f) {
		dfs(v, u);
	}
}

void calc(int root) {
	
	for (int i = 1; i <= n; i ++) vec[i].clear();
	dfs(root, 0);
	
	for (int i = 1; i <= n; i ++) {
		int cnt = 1;
		for (int j = 1; j <= n; j ++)
			cnt += cmp(j, i) == 1;
		rk[root][i] = cnt;
	}
	
}

int p;
vector<int> chry_ch(int u, int v) {
	if (u == v) return vector<int>({u});
	if (u == p || v == p) return vector<int>({u, v});
	return vector<int>({u, v, p});
}

int chry_rk(int i, int j) {
	if (i == j) return 1;
	return (i == p || j == p) ? 2 : 3;
}

bool vis[N];
vector<int> ch(int u, int v) {
	if (u == v) return vector<int>({u});
	for (int i = 1; i <= n; i ++) vis[i] = false;
	vector<int> ret;
	int now = u;
	while (now) {
		vis[now] = true;
		now = fa[now];
	}
	now = v;
	while (!vis[now]) {
		ret.push_back(now);
		now = fa[now];
	}
	int nnow = u;
	while (nnow != now) {
		ret.push_back(nnow);
		now = fa[now];
	}
	ret.push_back(now);
	return ret;
}

int main() {
	
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	
	cin >> tc >> n;
	for (int i = 1; i < n; i ++) {
		int u, v; cin >> u >> v, deg[u] ++, deg[v] ++;
		e[u].push_back(v), e[v].push_back(u); 
	}
	
	if (tc == 1) {
		p = 0;
		for (int i = 1; i <= n; i ++) if (deg[i] == n - 1) p = i;
		
		cin >> m;
		while (m --) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			vector<int> a = ox ? chry_ch(s, t) : vector<int>({s});
			vector<int> b = oy ? chry_ch(s, t) : vector<int>({t});
			int ans = 0;
			for (int i : a) for (int j : b) ans += chry_rk(i, j) <= r;
			cout << ans << "\n";
		}
	} else if (n <= 2000) {
		for (int i = 1; i <= n; i ++) calc(i);
		cin >> m;
		while (m --) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			vector<int> a = ox ? ch(s, t) : vector<int>({s});
			vector<int> b = oy ? ch(s, t) : vector<int>({t});
			int ans = 0;
			for (int i : a) for (int j : b) ans += rk[i][j] <= r;
			cout << ans << "\n";
		}
	}
	
	return 0;
}