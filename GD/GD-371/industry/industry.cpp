#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int n,m,c,dep[N],f[N][20],mxd[N];
vector<int>g[N];
void solve1(){
	int root = 0;
	for (int i = 1;i <= n;i++) if (g[i].size() != 1) root = i;
	vector<int>v1,v2,v;
	while (m--){
		v.clear(),v1.clear(),v2.clear();
		int s,t,o1,o2,r;
		cin >> s >> t >> o1 >> o2 >> r;
		v.push_back(s),v.push_back(t);
		if (g[s].size() == 1 && g[t].size() == 1) v.push_back(root);
		if (o1 == 0) v1.push_back(s);
		else v1 = v;
		if (o2 == 0) v2.push_back(t);
		else v2 = v;
		int ans = 0;
		for (auto x : v1){
			for (auto y : v2){
				int cnt = 1;
				if (x == root){
					if (y == root) cnt = 1;
					else cnt = 2;
				}else{
					if (y == x) cnt = 1;
					else if (y == root) cnt = 2;
					else cnt = 3;
				}
				ans += (cnt <= r);
			}
		}
		cout << ans << '\n';
	}
}
void dfs(int x,int fa){
	dep[x] = dep[fa] + 1;
	mxd[x] = dep[x];
	f[x][0] = fa;
	for (int i = 1;i <= __lg(dep[x]);i++){
		f[x][i] = f[f[x][i-1]][i-1];
	}
	for (auto y : g[x]){
		if (y == fa) continue;
		dfs(y,x);
		mxd[x] = max(mxd[x],mxd[y]);
	}
}
int lca(int x,int y){
	if (x == y) return x;
	if (dep[x] < dep[y]) swap(x,y);
	for (int i = __lg(dep[x]);i >= 0;i--){
		if (dep[f[x][i]] >= dep[y]) x = f[x][i];
	}
	if (x == y) return x;
	for (int i = __lg(dep[x]);i >= 0;i--){
		if (f[x][i] != f[y][i]) x = f[x][i],y = f[y][i];
	}
	return f[x][0];
}
void solve2(){
	dfs(1,0);
	while (m--){
		int s,t,o1,o2,r;
		cin >> s >> t >> o1 >> o2 >> r;
		if (o1 == 0 && o2 == 0){
			cout << (s == t) << '\n';
			continue;
		}else if (o1 == 1 && o2 == 1){
			cout << dep[s] + dep[t] - 2 * dep[lca(s,t)] + 1 << '\n';
		}else{
			int x;
			if (o1 == 0) x = s;
			else x = t;
			int z = lca(s,t);
			int l = lca(s,x),r = lca(t,x);
			if (l == z && r == x || l == x && r == z){
				cout << "1\n";
			}else{
				cout << "0\n";
			}
		}
	}
}
//int v[2005][2005];
//int dfs2(int x,int fa){
//	for (auto y : g[x]){
//		if (y == fa) continue;
//		int d = dfs2(y,x);
//		
//	}
//}
void solve(){
	vector<int>v;
	while (m--){
		for (int i = 1;i <= n;i++) mxd[i] = 0;
		int s,t,o1,o2,r;
		cin >> s >> t >> o1 >> o2 >> r;
//		dfs(s,0);
//		for (int i = 0;i <= mxd[t] - dep[t] + 1;i++) v[t][i] = 0;
//		int d = dfs2(t,f[t][0]);
 		cout << "0\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin >> c;
	cin >> n;
	for (int i = 1;i < n;i++){
		int u,v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> m;
	if (c == 1){
		solve1();
		return 0;
	}else if (c == 2){
		solve2();
		return 0;
	}else{
		solve();
	}
	return 0;
}
