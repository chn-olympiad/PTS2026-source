#include<bits/stdc++.h>
#define psb push_back
#define fi first
#define se second
#define endl '\n'
#define SZ(a) ((int)a.size())
using namespace std;
const int N=5005,mod=998244353;
int cas,t,n,inv[N],p[N][N],f[N],sz[N],ans;
vector<int> g[N];
void add(int &a,int b){a+=b;if(a>=mod)a-=mod;}
void dfs(int u,int fa){
	if(SZ(g[u])-(u>1)==0){
		p[u][1]=sz[u]=1;
		return;
	}
	for(int v:g[u]){
		if(v==fa)continue;
		dfs(v,u);
	}
	for(int i=1;i<=n;i++)p[u][i]=0;
	for(int v:g[u]){
		if(v==fa)continue;
		sz[u]=1;
		for(int i=0;i<=n;i++)f[i]=0;
		f[0]=1;
		for(int v2:g[u]){
			if(v2==fa||v2==v)continue;
			for(int i=sz[u];i>=0;i--){
				for(int j=1;j<=sz[v2];j++){
					add(f[i+j],1ll*f[i]*p[v2][j]%mod);
				}
				f[i]=0;
			}
			sz[u]+=sz[v2];
		}
		int sum=0;
		for(int i=0;i<=sz[u];i++){
			for(int j=1;j<=sz[v];j++){
				int x=1ll*f[i]*p[v][j]%mod*j%mod*inv[i+j]%mod;
				add(p[u][j+1],x),add(sum,x);
			}
		}
		add(ans,1ll*(1+mod-sum)*sz[v]%mod);
	}
	sz[u]=1;
	for(int v:g[u])if(v!=fa)sz[u]+=sz[v];
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>cas>>t;
	inv[1]=1;
	for(int i=2;i<N;i++)inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++)g[i].clear();
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			g[u].psb(v);
			g[v].psb(u);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<endl;
	}
	return 0;
}/*
0 1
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
5 7
3 8

 
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
