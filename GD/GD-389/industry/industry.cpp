#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<int> g[500005];
int d[500005],f[500005];
void dfs(int u,int fa){
	f[u]=fa;
	for (int v:g[u]){
		if (v==fa){
			continue;
		}
		d[v]=d[u]+1;
		dfs(v,u);
	}
}
int lca(int x,int y){
	if (d[x]<d[y]){
		swap(x,y);
	}
	while (d[x]>d[y]){
		x=f[x];
	}
	while (x!=y){
		x=f[x];
		y=f[y];
	}
	return x;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int n;
	cin>>n>>n;
	for (int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	int _;
	cin>>_;
	while (_--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if (!ox && !oy){
			cout<<(s==t)<<endl;
		}else if (ox && oy){
			cout<<d[s]+d[t]-d[lca(s,t)]*2+1<<endl;
		}else{
			cout<<1<<endl;
		}
	}
}
