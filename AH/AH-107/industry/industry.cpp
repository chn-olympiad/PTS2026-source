#include <bits/stdc++.h>
using namespace std;
#define int long long
int c;
int n, m;
const int N = 1e5 + 10;
vector <int> G[N];
int dis[N];
int f[N][25];
void dfs(int now, int fa) {
	f[now][0] = fa;
	dis[now] = dis[fa] + 1;
	for (int j = 1; j <= 24; j ++) {
		f[now][j] = f[f[now][j - 1]][j - 1];
	}
	for (auto u : G[now]) {
		if(u == fa) continue ;
		dfs(u, now);
	}
}
int lca(int x, int y) {
	if(dis[x] < dis[y]) swap(x, y);
	int del = dis[x] - dis[y];
	for (int i = 0; i <= 24; i ++) {
		if(((del >> i) & 1)) x = f[x][i];
	}
	if(x == y) return x;
	for (int i = 24; i >= 0; i --) {
		if(f[x][i] != f[y][i]) {
			x = f[x][i], y = f[y][i];
		}
	}
	return f[x][0];
}
struct node {
	vector <int> vec;
	int id;
	bool operator < (const node &W) const {
		int p = 0;
		while (p < vec.size() && p < W.vec.size()) {
			if(vec[p] != W.vec[p]) return vec[p] > W.vec[p];
			p ++;
		}
		return vec.size() > W.vec.size();
	}
	bool operator != (const node &W) const {
		int p = 0;
		if(vec.size() != W.vec.size()) return 1;
		while (p < vec.size() && p < W.vec.size()) {
			if(vec[p] != W.vec[p]) return 1;
			p ++;
		}
		return 0;
	}
} v[N];
void add(int fa, int s) {
	for (auto u : v[s].vec) {
		v[fa].vec.push_back(u + 1);
	}
}
void dfs1(int now, int fa) {
	if(G[now].size() == 1) {
		v[now].vec.push_back(1);
		return ;
	}
	for (auto u : G[now]) {
		if(u == fa) continue ;
		dfs1(u, now);
		add(now, u);
	}
}
void init() {
	for (int i = 1; i <= n; i ++) {
		v[i].id = i;
		v[i].vec.clear();
	}
}
signed main(void) {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c;
	cin >> n;
	for (int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(c == 2) {
		cin >> m;
		dfs(1, 0);
		while (m --) {
			int x, y, o1, o2, r;
			cin >> x >> y >> o1 >> o2 >> r;
			if(o1 == 0 && o2 == 0) cout << 1 << endl;
			else {
				int len = dis[x] + dis[y] - dis[lca(x, y)] * 2 + 1;
				if(o1 == 0) cout << 1 << endl;
				else if(o2 == 0) cout << 1 << endl;
				else cout << len << endl;
			}
		}
	}
	if(c == 5 || c == 6) {
		cin >> m;
		while (m --) {
			int x, y, o1, o2, r;
			cin >> x >> y >> o1 >> o2 >> r;
			init();
			dfs1(x, 0);
			for (int i = 1; i <= n; i ++) {
				sort(v[i].vec.begin(), v[i].vec.end());
				// for (auto u : v[i].vec) cout << u << ' ';
				// 	cout << endl;
			}
			sort(v + 1, v + n + 1);
			int pos = 0;
			for (int i = 1; i <= n; i ++) {
				if(v[i] != v[i - 1]) pos = i - 1;
				if(v[i].id == y) {
					break ;
				}
			}
			pos ++;
			cout << (pos <= r) << endl;
		}
	}
	return 0;
}
