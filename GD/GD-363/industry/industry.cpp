#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int c, n, m;
vector<int> G[100005];
int dep[100005];
int fa[100005][25];
int d[1000050], z;

void dfs(int x, int xfa){
	fa[x][0] = xfa;
	dep[x] = dep[xfa] + 1;
	for(auto y : G[x]){
		if(y != xfa){
			dfs(y, x);
		}
	}
}

int mylca(int x, int y){
	int z = dep[x] - dep[y];
	for(int i = 0; z; z >>= 1, i++){
		if(z & 1) x = fa[x][i];
	}	
	if(x == y) return x;
	for(int i = 20; i >= 0; i--){
		if(fa[x][i] != fa[y][i]){
			x = fa[x][i], y = fa[y][i];
		}
	}
	return fa[x][0];
}

int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> c >> n;
	for(int i = 1; i < n; i++){
		int u, v; cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
		d[u]++, d[v]++;	
	}
	for(int i = 1; i <= n; i++){
		if(d[i] == n - 1){
			z = i; break; 
		}
	}
	dfs(1, 0);
	for(int i = 1; i <= 20; i++){
		for(int j = 1; j <= n; j++){
			fa[j][i] = fa[fa[j][i - 1]][i - 1];
		}
	}
	cin >> m;
	while(m--){
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if(ox == 0 && oy == 0){
			if(s == t){
				cout << 1 << endl;
			}else{
				cout << 0 << endl;
			}
		}else if((ox ^ oy) == 1){
			cout << 1 << endl;
		}else{
			if(dep[s] < dep[t]){
				swap(s, t);
			}
			int lca = mylca(s, t); 
			if(lca == t){
				cout << dep[s] - dep[t] + 1;
			}else{
				cout << dep[s] - dep[lca] + dep[t] - dep[lca] + 1 << endl;
			}
		}	
	}
	return 0;
}
