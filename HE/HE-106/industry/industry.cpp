#include <bits/stdc++.h>
using namespace std;
int c,n,fa[20][100010],dep[100010]; vector<int> vec[100010];
void dfs(int now,int pa) {
	fa[0][now] = pa; dep[now] = dep[pa]+1;
	for(int i = 1; i <= 19; i++) fa[i][now] = fa[i-1][fa[i-1][now]];
	for(auto v:vec[now]) {
		if(v == pa) continue; dfs(v,now);
	}
}
int lca(int u,int v) {
	if(dep[u] < dep[v]) swap(u,v);
	for(int i = 19; i >= 0; i--) if(dep[fa[i][u]] >= dep[v]) u = fa[i][u];
	if(u == v) return u;
	for(int i = 19; i >= 0; i--) {
		if(fa[i][u] != fa[i][v]) u = fa[i][u],v = fa[i][v];
	} return fa[0][u];
}
int main() {
	freopen("industry.in","r",stdin); freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(false);
	cin >> c >> n; for(int i = 1; i < n; i++) {
		int u,v; cin >> u >> v;
		vec[u].push_back(v); vec[v].push_back(u);
	} 
	
	int XX = 0;
	for(int i = 1; i <= n; i++) {
		if(vec[i].size() == n-1) XX = i;
	}
	if(XX) {
		int m; cin >> m; 
		int o = 0;
		while(m--) {
			o++;
			int x,y,ox,oy,r; cin >> x >> y >> ox >> oy >> r;
			//if(o == 265) cerr << x << ' ' << y << ' ' << ox << ' ' << oy << ' ' << r << endl;
			vector<int> X,Y;
			if(!ox || x == y) X.push_back(x); else {
				X.push_back(x),X.push_back(y);
				if(x != XX && y != XX && x != y) X.push_back(XX);
			}
			if(!oy || x == y) Y.push_back(y); else {
				Y.push_back(x),Y.push_back(y);
				if(x != XX && y != XX && x != y) Y.push_back(XX);
			}
			int ans = 0;
			for(auto x:X) {
				for(auto y:Y) {
					int c = 3;
					if(x == y) c = 1;
					else if(x == XX || y == XX) c = 2;
					if(c <= r) ans++;
				}
			}
			//if(o == 265) cerr << ans << endl;
			printf("%d\n",ans);
		} return 0;
	}
	
	
	dfs(1,0);
	int m; cin >> m; while(m--) {
		int s,t,ox,oy,r; cin >> s >> t >> ox >> oy >> r;
		if(!ox && !oy && s != t) {puts("0"); continue;}
		if(!ox || !oy) {puts("1"); continue;}
		printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
	}
	return 0;
}
