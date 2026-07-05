#include<bits/stdc++.h>
using namespace std;
const int N = 2e5+7;
vector <int> e[N];
int c, n, m, siz[N];
void dfs(int u,int fa){
	siz[u] = 1;
	for(int i=0;i<e[u].size();i++) {
		int v = e[u][i];
		if(u == fa) continue;
		dfs(v,u);
		siz[u] += siz[v];
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c >> n;
	for(int i=1,u,v;i<=n-1;i++) {
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin >> m;
	for(int i=1,s,t,ox,oy,r;i<=m;i++) {
		cin >> s >> t >> ox >> oy >> r;
		memset(siz,0,sizeof(siz));
		dfs(s,s);
		int ans = -1, tot;
		for(int j=0;j<e[s].size();j++) {
			int v = e[s][j];
			if(ans < siz[v]) {
				ans = siz[v];
				tot = v;
			}
		}
		if(t == tot) cout << "1\n";
		else cout << "0\n";
	}
	return 0;
} 

