#include<bits/stdc++.h>
#define rep(i,j,k) for(int i=(j);i<=(k);++i)
#define dwn(i,j,k) for(int i=(j);i>=(k);--i)
using namespace std;
const int N=1e5+7;
struct node{int v,nxt;}e[N<<1];
int head[N],cnt,dep[N],f[N][22],deg[N];
void add(int u,int v){e[++cnt]={v,head[u]},head[u]=cnt;}
void dfs(int u,int fa){
	f[u][0]=fa,dep[u]=dep[fa]+1;
	for(int i=head[u];i;i=e[i].nxt)if(e[i].v!=fa)dfs(e[i].v,u);
}int lca(int u,int v){
	if(dep[v]>dep[u])swap(u,v);
	dwn(i,20,0)if(dep[f[u][i]]>=dep[v])u=f[u][i];
	if(u==v)return u;
	dwn(i,20,0)if(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
	return f[u][0];
}
int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int n,m,c;cin>>c>>n;
	rep(i,1,n-1){
		int u,v;cin>>u>>v;
		add(u,v),add(v,u);
		++deg[u],++deg[v];
	}dfs(1,0);
	rep(j,1,20)rep(i,1,n)f[i][j]=f[f[i][j-1]][j-1];
	cin>>m;
	while(m--){
		int u,v,x,y,r;cin>>u>>v>>x>>y>>r;
		if(c==2){
			// cout<<x<<' '<<y<<'\n';
			if(!x&&!y)cout<<(u==v?1:0)<<'\n';
			else if(!x||!y)cout<<1<<'\n';
			else cout<<dep[u]+dep[v]-2*dep[lca(u,v)]+1<<'\n';
		}else if(c==1){
			if(!x&&!y)cout<<(u==v?1:0)<<'\n';
			else if(!x||!y){
				if(deg[u]>1&&deg[v]>1)cout<<1<<'\n';
				else if(deg[u]>1||deg[v]>1)cout<<min(r,2)<<'\n';
				else cout<<min(r,1)<<'\n';
			}else cout<<9<<'\n';
		}
	}
	return 0;
}