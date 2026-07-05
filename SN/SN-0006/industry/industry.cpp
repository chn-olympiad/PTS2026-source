#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector<int> g[N];
int n,d[N],f[30][N];
void dfs(int x,int fa){
	d[x]=d[fa]+1;
	f[0][x]=fa;
	for(int y:g[x]){
		if(y==fa) continue;
		dfs(y,x);
	}
}
int lca(int x,int y){
	for(int i=29;i>=0;i--)
	    if(d[f[i][x]]>=d[y]) x=f[i][x];
	for(int i=29;i>=0;i--)
	    if(d[f[i][y]]>=d[x]) y=f[i][y];
	if(x==y) return x;
	for(int i=29;i>=0;i--)
	    if(f[i][x]!=f[i][y]) x=f[i][x],y=f[i][y];
	return f[0][x];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int Cc;cin>>Cc;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=29;i++)
	    for(int j=1;j<=n;j++)
	        f[i][j]=f[i-1][f[i-1][j]];
	int q;cin>>q;
	for(int i=1;i<=q;i++){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		if(Cc==2){
			if(ox && oy) cout<<d[s]+d[t]-d[lca(s,t)]*2+1<<'\n';
			else if(ox || oy) cout<<1<<'\n';
			else{
				if(ox==oy) cout<<1<<'\n';
				else cout<<0<<'\n';
			}
		}
	}
}
