#include<bits/stdc++.h>
using namespace std;
#define ve vector
#define ll long long
#define pb push_back
#define int ll
#define intz(x,y) memset((x),(y),sizeof(x))
const int N=5005,mod=998244353;
ve<int>e[N];
int f[N][N],g[N][N],siz[N],w[N][N],W[N][N],c[N][N],sum[N],inv[N];
int qp(int x,int y){int res=1;for(;y;y>>=1,x=x*x%mod)if(y&1)res=res*x%mod;return res;}
void dfs(int u,int fa){
	siz[u]=1;
	if(e[u].size()==1&&u!=1)f[u][1]=0,g[u][1]=1;
	for(int v:e[u])if(v^fa)
		dfs(v,u),siz[u]+=siz[v];
	for(int v:e[u])if(v^fa){
		int tot=0,S=1;w[0][0]=c[0][0]=1;
		for(int V:e[u])if((V^fa)&&(V^v)){
			S=S*sum[V]%mod;
			int iv=qp(sum[V],mod-2);++tot;
			for(int j=0;j<=siz[u];j++)c[tot][j]=w[tot][j]=W[tot][j]=0;
			for(int j=0;j<=siz[u]-1-siz[v];j++)
				for(int i=1;i<=siz[V];i++){
					int p=g[V][i]*qp(sum[V],mod-2)%mod;
					(w[tot][j+i]+=w[tot-1][j]*g[V][i]%mod)%=mod,
					(W[tot][j+i]+=(W[tot-1][j]+f[V][i]*c[tot-1][j]%mod)*p%mod)%=mod,
					(c[tot][j+i]+=c[tot-1][j]*p%mod)%=mod;
				}
		}
//		if(u==1){
//			cerr<<v<<'\n';
//			for(int i=1;i<=siz[u];i++)cerr<<W[tot][i]<<' ';cerr<<'\n'; 
//			for(int i=1;i<=siz[u];i++)cerr<<w[tot][i]<<' ';cerr<<'\n'; 
//			cerr<<S<<'\n';
//		}
		int iv=qp(sum[v],mod-2);S=qp(S,mod-2);
		for(int i=1;i<=siz[v];i++)
			for(int j=0;j<=siz[u]-1-siz[v];j++)
				(f[u][i+1]+=i*inv[j+i]%mod*(
					(siz[u]-1-siz[v])*g[v][i]%mod*iv%mod*w[tot][j]%mod*S%mod+
					f[v][i]*w[tot][j]%mod*S%mod+
				 	W[tot][j]*g[v][i]%mod*iv%mod)%mod)%=mod,
				(g[u][i+1]+=w[tot][j]*g[v][i]%mod)%=mod;
	}
	for(int j=1;j<=siz[u];j++)(sum[u]+=g[u][j])%=mod;
//	cerr<<"*"<<u<<'\n';
//	for(int i=1;i<=siz[u];i++)
//		cerr<<f[u][i]<<' ';cerr<<'\n';
}
void solve(){
	intz(f,0),intz(g,0),intz(sum,0);
	int n;cin>>n;
	for(int i=1,u,v;i<n;i++)
		cin>>u>>v,e[u].pb(v),e[v].pb(u);
	dfs(1,0);
	int ans=0;
	for(int i=1;i<=n;i++)(ans+=f[1][i])%=mod;
	cout<<ans<<'\n';
	for(int i=1;i<=n;i++)e[i].clear();
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;cin>>c>>t;
	for(int i=1;i<=N-5;i++)inv[i]=qp(i,mod-2);
	while(t--)solve();
	return 0;
}
/*
0 1
3
1 2
1 3

0 1
5
1 2
1 3
2 4
2 5

0 2
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
4 7
3 8
*/
