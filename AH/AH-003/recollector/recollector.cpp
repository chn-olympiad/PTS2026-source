#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pb push_back
#define fi first
#define se second
#define mkp make_pair
#define pii pair<int,int>
#define chkmax(a,b) a=max(a,b)
#define chkmin(a,b) a=min(a,b)
using namespace std;
const int N=5e3+5,mod=998244353;
int Testid,T,n;
vector<int> to[N];
int dep[N],sz[N],iv[N<<1];
inline int fpow(int a,int b){
	int res=1;
	for(;b;b>>=1,a=1ll*a*a%mod)if(b&1)res=1ll*a*res%mod;
	return res;
}
int f[N][N];
void adde(int a,int b){to[a].pb(b),to[b].pb(a);}
void dfs(int u,int fa){
	sz[u]=1;
	for(int v:to[u])if(v!=fa){
		dfs(v,u);
		chkmax(dep[u],dep[v]);
		sz[u]+=sz[v];
	}
	dep[u]++;
}
inline void upd(int& x){if(x>=mod)x-=mod;}
inline int add(int x,int y){upd(x+=y); return x;}
inline int del(int x,int y){upd(x+=mod-y); return x;}
int g[N][N],h[N],q[N];
int ans[N];
void dfs1(int u,int fa){
	if(dep[u]==1){f[u][1]=1; return ;}
	int tot=0;
	for(int v:to[u])if(v!=fa)tot+=dep[v];
	for(int i=1;i<=tot;i++)g[u][i]=0;
	g[u][0]=1,tot=0;
	for(int v:to[u])if(v!=fa){
		dfs1(v,u);
		for(int i=0;i<=tot+dep[v];i++)h[i]=0;
		for(int i=0;i<=tot;i++)for(int j=1;j<=dep[v];j++)
			upd(h[i+j]+=1ll*g[u][i]*f[v][j]%mod);
		tot+=dep[v];
		for(int i=0;i<=tot;i++)
			g[u][i]=h[i],h[i]=0;
	}
	for(int i=0;i<=dep[u];i++)f[u][i]=0;
	for(int v:to[u])if(v!=fa){		
		for(int i=0;i<=tot;i++)
			h[i]=g[u][i];
		int mx=dep[v];
		while(f[v][mx]==0)mx--;
		int inv=fpow(f[v][mx],mod-2);
		for(int i=tot-dep[v];~i;i--){
			q[i]=1ll*h[i+mx]*inv%mod;
			for(int j=0;j<=mx;j++)
				upd(h[i+j]+=mod-1ll*q[i]*f[v][j]%mod);
		}
		for(int i=tot-dep[v];~i;i--)for(int j=1;j<=dep[v];j++){
			int cur=1ll*j*iv[i+j]%mod;
			int d=1ll*f[v][j]*q[i]%mod*cur%mod;
			upd(ans[v]+=d),upd(f[u][j+1]+=d);
		}
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)dep[i]=0,sz[i]=0,ans[i]=0;
	for(int i=1;i<=n;i++)to[i].clear();
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		adde(u,v);
	}
	dfs(1,0),dfs1(1,0);
	int res=0;
	for(int i=2;i<=n;i++)ans[i]=del(1,ans[i]);
	for(int i=2;i<=n;i++)
		upd(res+=1ll*ans[i]*sz[i]%mod);
	cout<<res<<'\n';
}
void init(){
	for(int i=1;i<(N<<1);i++)iv[i]=fpow(i,mod-2);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Testid>>T;
	init();
	while(T--)solve();
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/
