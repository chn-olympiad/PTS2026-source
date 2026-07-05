#include <bits/stdc++.h>
#define endl '\n'
#define ll long long
using namespace std;
bool M1;
const int N = 1e5 + 10;
int c, n, m;
vector<int> g[N];
namespace A{
	int root;
	int F(int x, int y){
		if (x == root) return y == root ? 1 : 2;
		if (x == y) return 1;
		if (y == root) return 2;
		return 3;
	}
	vector<int> path(int x, int y){
		if (x == y) return {x};
		if (x == root || y == root) return {x, y};
		return {x, y, root}; 
	}
	void solve(){
		root = - 1;
		for (int i = 1; i <= n; i++){
			if (g[i].size() == n - 1) root = i;
		}
		cin >> m;
		for (int i = 1; i <= m; i++){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector<int> vecx, vecy;
			if (! ox) vecx = {s};
			else vecx = path(s, t);
			if (! oy) vecy = {t};
			else vecy = path(s, t);
			int cnt = 0;
			for (int x : vecx) for (int y : vecy) cnt += F(x, y) <= r;
			cout << cnt << endl;
		}
	}
}
namespace B{
	int cnt, dis[N], eul[N * 2], pos[N], st[N * 2][20];
	void dfs(int u, int fno){
		dis[u] = dis[fno] + 1;
		eul[++ cnt] = u, pos[u] = cnt;
		for (int v : g[u]){
			if (v == fno) continue;
			dfs(v, u), eul[++ cnt] = u;
		}
	}
	int lca(int x, int y){
		x = pos[x], y = pos[y];
		if (x > y) swap(x, y);
		int k = __lg(y - x + 1);
		return eul[min(st[x][k], st[y - (1 << k) + 1][k])];
	}
	int dist(int x, int y){
		return dis[x] + dis[y] - dis[lca(x, y)] * 2 + 1;
	}
	void solve(){
		dfs(1, 0);
		for (int i = 1; i <= cnt; st[i][0] = pos[eul[i]], ++ i ) ;
		for (int j = 1; j < 20; j++){
			for (int i = 1; i + (1 << j) - 1 <= cnt; i++){
				st[i][j] = min(st[i][j - 1], st[i + (1 << j - 1)][j - 1]);
			}
		}
		cin >> m;
		for (int i = 1; i <= m; i++){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox && oy) cout << dist(s, t) << endl;
			else if (ox || oy) cout << 1 << endl;
			else cout << (s == t ? 1 : 0) << endl;
		}
	}
}
namespace BF{
	const int N = 2010;
	int cnt[N], dist[N], f[N][N];
	vector<int> vec[N], A[N];
	void dfs(int u, int fno){
		dist[u] = 1;
		for (int v : g[u]){
			if (v == fno) continue;
			dfs(v, u), dist[u] = max(dist[u], dist[v] + 1);
		}
	}
	void merge(int u, int v){
		if (A[u].size() < A[v].size()) swap(A[u], A[v]);
		for (int x : A[v]) A[u].push_back(x);
	}
	int Comp(int x, int y){
		for (int i = 0; i < min(A[x].size(), A[y].size()); i++){
			if (A[x][i] < A[y][i]) return 1;
			if (A[x][i] > A[y][i]) return 0;
		}
		return A[x].size() > A[y].size();
	}
	void solve(){
		const int LIM = 45;
		for (int rt = 1; rt <= n; rt++){
			dfs(rt, 0);
			for (int i = 1; i <= n; cnt[i] = 0, vec[i].clear(), ++ i ) ;
			for (int i = 1; i <= n; i++){
				++ cnt[dist[i]], vec[dist[i]].push_back(i);
			}
			for (int i = n; i >= 1; cnt[i] += cnt[i + 1], -- i ) ;
			for (int i = 1; i <= n; i++){
				for (int u : vec[i]) for (int v : g[u]){
					if (dist[v] > dist[u]) continue;
					merge(u, v), A[u].push_back(f[rt][v]), A[v].clear();
					sort(A[u].begin(), A[u].end());
					while (A[u].size() > LIM) A[u].pop_back();
				}
				sort(vec[i].begin(), vec[i].end(), [](int x, int y){
					return Comp(x, y);
				});
				for (int j = 0; j < vec[i].size(); j++){
					if (! j) f[rt][vec[i][j]] = cnt[i + 1] + 1;
					else if (! Comp(vec[i][j - 1], vec[i][j])) f[rt][vec[i][j]] = f[rt][vec[i][j - 1]];
					else f[rt][vec[i][j]] = f[rt][vec[i].front()] + j;
				}
			}
			A[rt].clear();
		}
		cin >> m;
		for (int i = 1; i <= m; i++){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			cout << (f[s][t] <= r ? 1 : 0) << endl;
		}
	}
}
namespace lyl{
	void solve(){
		cout << "Liyelin AK IOI.\n" ;
	}
}
bool M2;
signed main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cerr << 1.0 * fabs(&M1 - &M2) / 1024 / 1024 << " MB\n" ;
	cin >> c >> n;
	for (int i = 1, u, v; i < n; i++){
		cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
	}
	if (c == 1) A::solve();
	else if (c == 2) B::solve();
	else if (c <= 4) lyl::solve();
	else if (c <= 8) BF::solve();
	cerr << 1000 * clock() / CLOCKS_PER_SEC << " MS\n" ;
	return 0;
}