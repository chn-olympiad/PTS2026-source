#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,deg[N],rt,fa[N][20],dep[N];
vector<int> p[N];
int f(int x,int y){if(x==y) return 1;if(x==rt||y==rt) return 2;return 3;}
void dfs(int u,int f){
	fa[u][0]=f,dep[u]=dep[f]+1;
	for(int v:p[u])if(v!=f) dfs(v,u);
}int LCA(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int k=19;~k;k--)if(dep[fa[x][k]]>=dep[y]) x=fa[x][k];
	if(x==y) return x;
	for(int k=19;~k;k--)if(fa[x][k]!=fa[y][k]) x=fa[x][k],y=fa[y][k];
	return fa[x][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++) cin>>u>>v,p[u].push_back(v),p[v].push_back(u),deg[u]++,deg[v]++;
	cin>>m;
	if(c==1){
		for(int i=1;i<=n;i++)if(deg[i]>1) rt=i;
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> sx,sy;
			sx.push_back(s),sy.push_back(t);
			if(s!=t&&ox) sx.push_back(t);
			if(s!=t&&oy) sy.push_back(s);
			if(s!=rt&&t!=rt&&s!=t&&ox) sx.push_back(rt);
			if(s!=rt&&t!=rt&&s!=t&&oy) sy.push_back(rt);
			for(int v:sx)for(int u:sy)if(f(v,u)<=r) ans++;
			cout<<ans<<'\n';
		}return 0;
	}if(c==2){
		dfs(1,0);
		for(int i=1;i<20;i++)for(int u=1;u<=n;u++) fa[u][i]=fa[fa[u][i-1]][i-1];
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy) cout<<(s==t)<<'\n';
			else if(!ox||!oy) cout<<1<<'\n';
			else cout<<dep[s]+dep[t]-dep[LCA(s,t)]*2+1<<'\n';
		}
	}
	return 0;
}

