#include <queue>
#include <algorithm>
#include <iostream>
#include <cstring>
#include <set>
#include <ctime>
#include <random>
#define x first
#define y second
using namespace std;
typedef pair<int, int> PII;
const int N = 1e5 + 10;
int Tid;
int n, q, rt = 1, ind[N], fa[N], cnt[N];
int st[N], dep[N];
vector<int> g[N];
vector<int> count(int u, int v) {
	if(u == v) return {u};
	if(u == rt || v == rt) return {rt, rt ^ u ^ v};
	return {rt, u, v};
	vector<int> all, pt, tmp;
	while(u) {
		pt.push_back(u);
		st[u] = 1;
		u = fa[u];
	}
	bool flg = 0;
	while(v) {
		pt.push_back(v);
		st[v] ++;
		if(!flg && st[v] == 2) {
			tmp.push_back(v);
			flg = 1;
		}
		v = fa[v];
	}
	for(auto o : pt) if(st[o] == 1) tmp.push_back(o);
	for(auto o : pt) st[o] = 0;
	return tmp;
}
int mdist[N], idx, rk[N], fat[N];
vector<int> all[N], w[N];
void dfs(int u, int fa) {
	mdist[u] = 0, fat[u] = fa;
	for(auto v : g[u]) {
		if(v == fa) continue;
		dfs(v, u);
		mdist[u] = max(mdist[u], mdist[v] + 1);
	}
}
int f[N][20];
void dfs2(int u, int fa) {
	f[u][0] = fa, dep[u] = dep[fa] + 1;
	for(int i = 1; i < 20; i ++) f[u][i] = f[f[u][i - 1]][i - 1];
	for(auto v : g[u]) {
		if(v == fa) continue;
		dfs2(v, u);
	}
}
int LCA(int a, int b) {
	if(dep[a] < dep[b]) swap(a, b);
	for(int i = 19; i >= 0; i --)
		if(dep[f[a][i]] >= dep[b]) a = f[a][i];
	if(a == b) return a;
	for(int i = 19; i >= 0; i --)
		if(f[a][i] ^ f[b][i]) a = f[a][i], b = f[b][i];
	return f[a][0];
}
int dist(int a, int b) {
	int lca = LCA(a, b);
	return dep[a] + dep[b] - dep[lca] - dep[f[lca][0]];
}
signed main() {
	ios::sync_with_stdio(0), cin.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> Tid;
	cin >> n;
	if(Tid == 1) {
		for(int i = 1, a, b; i < n; i ++) {
			cin >> a >> b;
			ind[a] ++, ind[b] ++;
		}
		for(int i = 1; i <= n; i ++)
			if(ind[i] > 1) rt = i;
		cin >> q;
		for(int i = 1; i <= n; i ++)
			if(i != rt) fa[i] = rt;
		for(int i = 1, s, t, ox, oy, r; i <= q; i ++) {
			cin >> s >> t >> ox >> oy >> r;
			vector<int> x, y; // root, leaf
			if(ox == 0) x = count(s, s);
			else x = count(s, t);
			if(oy == 0) y = count(t, t);
			else y = count(s, t);
			cnt[1] = cnt[2] = cnt[3] = 0;
//			for(auto o : x) cout << o << ' '; cout << '\n';
//			for(auto o : y) cout << o << ' '; cout << '\n';
			for(auto o : x) {
				for(auto p : y) {
					if(o == rt) {
						if(p == rt) cnt[1] ++;
						else cnt[2] ++;
					}
					else {
						if(p == rt) cnt[2] ++;
						else if(p == o) cnt[1] ++;
						else cnt[3] ++;
					}
				}
			}
			cnt[2] += cnt[1], cnt[3] += cnt[2];
			cout << cnt[min(r, 3)] << '\n';
		}
	}
	else if(Tid == 2) {
		for(int i = 1, a, b; i < n; i ++) {
			cin >> a >> b;
			g[a].push_back(b), g[b].push_back(a);
		}
		cin >> q;
		dfs2(1, 0);
		for(int i = 1, s, t, ox, oy, r; i <= q; i ++) {
			cin >> s >> t >> ox >> oy >> r;
			if(ox == 0 && oy == 0) {
				cout << (s == t) << '\n';
			}
			else if(ox == 0 && oy == 1) {
				cout << 1 << '\n';
			}
			else if(ox == 1 && oy == 0) {
				cout << 1 << '\n';
			}
			else {
				cout << dist(s, t) << '\n';
			}
		}
	}
	else {
		for(int i = 1, a, b; i < n; i ++) {
			cin >> a >> b;
			g[a].push_back(b), g[b].push_back(a);
		}
		cin >> q;
		for(int i = 1, s, t, ox, oy, r; i <= q; i ++) {
			cin >> s >> t >> ox >> oy >> r;
			dfs(s, 0);
			for(int i = 0; i <= n; i ++) rk[i] = 0, all[i].clear(), w[i].clear();
			for(int i = 1; i <= n; i ++)
				all[mdist[i]].push_back(i);
			idx = 0;
			for(int i = 0; i <= n; i ++) {
				for(auto o : all[i]) {
					for(auto v : g[o]) {
						if(v != fat[o]) w[o].push_back(rk[v]);
					}
					sort(w[o].begin(), w[o].end(), greater<int>());
				}
				sort(all[i].begin(), all[i].end(), [&](int a, int b) {
					return w[a] < w[b];
				});
				for(int j = 0; j < all[i].size(); j ++) {
					if(j && w[all[i][j]] == w[all[i][j - 1]])
						rk[all[i][j]] = rk[all[i][j - 1]];
					else rk[all[i][j]] = ++ idx;
				}
			}
//			for(int i = 1; i <= n; i ++)
//				cout << rk[i] << ' '; cout << '\n';
			cout << (idx - rk[t] + 1 <= r) << '\n';
		}
	}
	return 0;
}
