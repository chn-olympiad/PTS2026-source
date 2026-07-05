#include<bits/stdc++.h>
#define N 5007
#define mod 998244353
#define ll long long

using namespace std;

ll qpow(ll k,ll x){
	ll r=1;
	for(;x;k=k*k%mod,x>>=1) if(x&1) r=r*k%mod;
	return r;
}

int n,siz[N];
ll f[N][N],g[N][N],g_[N],ans,inv[N];
vector<int> G[N];

void dfs(int u,int fa){
	siz[u]=1,g[u][0]=1;
	if(G[u].size()==!!fa) return f[u][1]=1,void();
	for(int v:G[u]) if(v!=fa){
		dfs(v,u);
		for(int i=0;i<siz[u];i++) g_[i]=g[u][i],g[u][i]=0;
		for(int i=0;i<siz[u];i++) if(g_[i]){
			for(int j=1;j<=siz[v];j++) if(f[v][j]){
				(g[u][i+j]+=g_[i]*f[v][j])%=mod;
			}
		}
		siz[u]+=siz[v];
	}
	for(int v:G[u]) if(v!=fa){
//		for(int i=0;i<siz[u];i++) g_[i]=g[u][i],g[u][i]=0;
//		int x=1;
//		while(!f[v][x]) x++;
//		ll inv_=qpow(f[v][x],mod-2)%mod;
//		for(int i=0;i<siz[u]-siz[v];i++){
//			g[u][i]=g_[i+x]*inv_%mod;
//			for(int j=x+1;j<=siz[v];j++) (g_[i+j]-=g[u][i]*f[v][j])%=mod;
//		}
//		for(int i=1;i<=siz[v];i++){
//			for(int j=0;j<siz[u]-siz[v];j++){
//				ll p=f[v][i]*g[u][j]%mod*i%mod*inv[i+j]%mod;
//				(f[u][i+1]+=p)%=mod,(ans+=p*siz[v])%=mod;
//			}
//		}
//		for(int i=0;i<siz[u]-siz[v];i++) g_[i]=g[u][i],g[u][i]=0;
//		for(int i=0;i<siz[u]-siz[v];i++){
//			for(int j=1;j<=siz[v];j++){
//				(g[u][i+j]+=g_[i]*f[v][j])%=mod;
//			}
//		}
		for(int i=0;i<siz[u];i++) g_[i]=g[u][i];
		int x=1;
		while(!f[v][x]) x++;
		ll inv_=qpow(f[v][x],mod-2)%mod;
		for(int i=0;i<siz[u]-siz[v];i++){
			g_[i]=g_[i+x]*inv_%mod;
			if(g_[i]) for(int j=x+1;j<=siz[v];j++) if(f[v][j]) (g_[i+j]-=g_[i]*f[v][j])%=mod;
		}
		for(int i=1;i<=siz[v];i++) if(f[v][i]){
			for(int j=0;j<siz[u]-siz[v];j++) if(g_[j]){
				ll p=f[v][i]*g_[j]%mod*i%mod*inv[i+j]%mod;
				(f[u][i+1]+=p)%=mod,(ans+=p*siz[v])%=mod;
			}
		}
	}
}

void mian(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++) G[i].clear(),inv[i]=qpow(i,mod-2);
	for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
	memset(f,0,sizeof(f)),memset(g,0,sizeof(g)),ans=0;
	dfs(1,0),ans=-ans;
	for(int i=2;i<=n;i++) (ans+=siz[i])%=mod;
	printf("%lld\n",(ans+mod)%mod);
}

int main()
{
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	int T;scanf("%*d%d",&T);
	while(T--) mian();
	return 0;
}
