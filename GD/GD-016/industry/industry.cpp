#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int c, n, m, dep[N], fa[N][18], deg[N], rt, id1[N], id2[N], rk[N];
vector <int> e[N], st[N];
void dfs(int x, int p){
	fa[x][0] = p, dep[x] = dep[p] + 1;
	for(int i = 1; i <= 17; i++) fa[x][i] = fa[fa[x][i - 1]][i - 1];
	for(int i: e[x]) if(i != p) dfs(i, x);
}
int lca(int x, int y){
	if(dep[x] < dep[y]) swap(x, y);
	for(int i = 17; ~i; i--) if(dep[fa[x][i]] >= dep[y]) x = fa[x][i];
	for(int i = 17; ~i; i--) if(fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
	return x == y? x: fa[x][0];
}
int frk(int x, int y){
	if(x == y) return 1;
	if(x == rt) return 2;
	return y == rt? 2: 3;
}
vector <int> pth(int x, int y){
	vector <int> ans;
	while(x != y){
		if(dep[x] < dep[y]) swap(x, y);
		ans.push_back(x), x = fa[x][0];
	}
	ans.push_back(x); return ans;
}
void dfs2(int x, int p){
	fa[x][0] = p, dep[x] = dep[p] + 1;
	for(int t = fa[x][0]; t; t = fa[t][0]) st[t].push_back(x);
	for(int i: e[x]) if(i != p) dfs2(i, x);
}
int cmp(int x, int y){
	sort(st[x].begin(), st[x].end(), [&](int x, int y){ return rk[x] > rk[y];});
	sort(st[y].begin(), st[y].end(), [&](int x, int y){ return rk[x] > rk[y];});
	for(int i = 0; i < min(st[x].size(), st[y].size()); i++){
		if(rk[st[x][i]] < rk[st[y][i]]) return 1;
		else if(rk[st[x][i]] > rk[st[y][i]]) return 0;
	}
	return st[x].size() < st[y].size();
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> c >> n;
	if(c == 1){
		for(int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u), deg[u]++, deg[v]++;
		for(int i = 1; i <= n; i++) if(deg[i] == n - 1) rt = i;
		dfs(1, 0);
		cin >> m;
		while(m--){
			int s, t, ox, oy, r; vector <int> cx, cy;
			cin >> s >> t >> ox >> oy >> r;
			if(!ox) cx = {s};
			else cx = pth(s, t);
			if(!oy) cy = {t};
			else cy = pth(s, t);
			int ans = 0;
			for(int i: cx) for(int j: cy) if(frk(i, j) <= r) ans++;
			cout << ans << '\n';
		}
		return 0;
	}
	if(c == 2){
		for(int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
		dfs(1, 0);
		cin >> m;
		while(m--){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if(!ox && !oy){ cout << (s == t) << '\n'; continue;}
			if(ox && oy){ cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n'; continue;}
			cout << "1\n";
		}
		return 0;
	}
	if(c >= 5){
		for(int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
		cin >> m;
		while(m--){
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			for(int i = 1; i <= n; i++) st[i].clear(), id1[i] = i;
			dfs2(s, 0);
			sort(id1 + 1, id1 + n + 1, [&](int x, int y){ return dep[x] > dep[y];});
			for(int i = 1; i <= n; i++){
				for(int j = i - 1; ~j; j--) if(j == 0 || cmp(id2[j], id1[i])){
					for(int k = i; k > j + 1; k--) id2[k] = id2[k - 1];
					id2[j + 1] = id1[i];
					break;
				}
				for(int j = 1, sm = 1; j <= n; j++){
					int t = j;
					while(t < n && !cmp(id2[j], id2[t + 1]) && !cmp(id2[t + 1], id2[j])) t++;
					for(int l = j; l <= t; l++) rk[id2[l]] = sm;
					j = t, sm++;
				}
			}
			int ts = 1;
			for(int i = 1; i <= n; i++) ts += rk[i] > rk[t];
			cout << (ts <= r) << '\n';
		}
		return 0;
	}
	return 0;
}
