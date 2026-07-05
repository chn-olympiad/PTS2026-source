#include <bits/stdc++.h>
#define fi first
#define se second
#define pii pair<int,int>
using namespace std;
const int N = 1e5 + 5,LG = 15;

int c,n,m;
int deg[N];
vector<int> e[N];
int s,t,ox,oy,rk;
namespace SOL1{
	int rt;
	int get(int tx,int ty){
		if (tx && ty) return 1;
		if (tx && !ty) return (rk >= 2);
		if (!tx && ty) return (rk >= 2);
		return (rk >= 3);
	}
	void solve(){
		for (int i = 1;i <= n;i++) if (deg[i] == n - 1) rt = i;
		while (m--){
			cin >> s >> t >> ox >> oy >> rk;
			if (s == t) cout << 1 << "\n";
			else{
				int tx = (s == rt),ty = (t == rt);
				if (ox == 0 && oy == 0) cout << get(tx,ty) << "\n";
				else if (ox == 1 && oy == 0){
					if (tx && !ty) cout << 1 + get(1,0) << "\n";
					else if (!tx && ty) cout << 1 + get(0,1) << "\n";
					else cout << 1 + get(1,0) + get(0,0) << "\n";
				}else if (ox == 0 && oy == 1){
					if (tx && !ty) cout << 1 + get(1,0) << "\n";
					else if (!tx && ty) cout << 1 + get(0,1) << "\n";
					else cout << 1 + get(0,1) + get(0,0) << "\n";
				}else{
					if (tx || ty) cout << 2 + get(0,1) + get(1,0) << "\n";
					else cout << 3 + get(1,0) * 2 + get(0,0) * 2 + get(0,1) * 2 << "\n";
				}
			}
		}
	}
}
namespace SOL2{
	int dep[N],siz[N],son[N],fat[N];
	int idx,dfn[N],ys[N],top[N];
	void dfs1(int u,int fa){
		siz[u] = 1;dep[u] = dep[fa] + 1;fat[u] = fa;
		for (int v : e[u]) if (v != fa){dfs1(v,u);siz[u] += siz[v];if (siz[v] > siz[son[u]]) son[u] = v;}
	}
	void dfs2(int u,int tp){
		ys[dfn[u] = ++idx] = u;top[u] = tp;if (son[u]) dfs2(son[u],tp);
		for (int v : e[u]) if (v != fat[u] && v != son[u]) dfs2(v,v);
	}
	int get_lca(int u,int v){
		while (top[u] != top[v]){
			if (dep[top[u]] < dep[top[v]]) swap(u,v);
			u = fat[top[u]];
		}if (dep[u] > dep[v]) swap(u,v);return u;
	}
	int dis(int u,int v){
		int lca = get_lca(u,v);
		return dep[u] + dep[v] - 2 * dep[lca];
	}
	void solve(){
		dfs1(1,0);dfs2(1,1);
		while (m--){
			cin >> s >> t >> ox >> oy >> rk;
			if (ox == 0 && oy == 0) cout << (s == t) << "\n";
			else if (ox == 0 && oy == 1) cout << 1 << "\n";
			else if (ox == 1 && oy == 0) cout << 1 << "\n";
			else cout << dis(s,t) + 1 << "\n";
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin >> c >> n;
	for (int i = 1,u,v;i < n;i++){
		cin >> u >> v;deg[u]++;deg[v]++;
		e[u].push_back(v),e[v].push_back(u);
	}cin >> m;
	if (c == 1) SOL1::solve();
	else SOL2::solve();
	return 0;
}
/*

*/ 
