#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
int c,t,n,f[N][N],sz[N],mn[N],mx[N],ans[N],inv[N],tinv[N],pans;
vector<int>G[N];
int Pow(int a,int n){
	int ans=1;
	while(n){
		if(n&1)ans=1ll*ans*a%mod;
		a=1ll*a*a%mod,n>>=1;
	}
	return ans;
}
void dfs(int u,int fa){
	ans[u]=0;
	bool lug=0;
	f[u][0]=1,sz[u]=mx[u]=0,mn[u]=mod;
	for(int v:G[u]){
		if(v==fa)continue;
		lug=1;
		dfs(v,u);
		for(int i=sz[u];i>=0;i--){
			int x=f[u][i];f[u][i]=0;
			for(int j=1;j<=sz[v];j++)
				f[u][i+j]=(f[u][i+j]+1ll*x*f[v][j])%mod;
		}
		sz[u]+=sz[v],mn[u]=min(mn[u],mn[v]),mx[u]=max(mx[u],sz[v]);
	}
	if(!lug){
		sz[u]=mn[u]=1;
		f[u][1]=1,f[u][0]=0;
		tinv[u]=1;
		return;
	}
	int h[N];
	memset(h,0,sizeof h);
	for(int v:G[u]){
		if(v==fa)continue;
		int g[N];int M=sz[u]-sz[v];
		for(int i=0;i<=M;i++){
			g[i]=f[u][i+mn[v]];int m=min(sz[v],i+mn[v]);
			for(int j=mn[v]+1;j<=m;j++)
				g[i]=(g[i]-1ll*g[i+mn[v]-j]*f[v][j])%mod;
			g[i]=1ll*g[i]*tinv[v]%mod;
			for(int j=mn[v];j<=sz[v];j++){
				h[j+1]=(h[j+1]+1ll*j*inv[j+i]%mod*f[v][j]%mod*g[i]%mod)%mod;
				ans[v]=(ans[v]+1ll*i*inv[j+i]%mod*f[v][j]%mod*g[i]%mod)%mod;
			}
		}
	}
	swap(f[u],h),sz[u]=mx[u]+1,mn[u]++,tinv[u]=Pow(f[u][mn[u]],mod-2);
}
void dfs_(int u,int fa){
	pans=(pans+ans[u])%mod;
	for(int v:G[u]){
		if(v==fa)continue;
		ans[v]=(ans[v]+ans[u])%mod;
		dfs_(v,u);
	} 
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	scanf("%d%d",&c,&t);
	inv[0]=inv[1]=1;
	for(int i=2;i<N;i++)
		inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
	while(t--){
		scanf("%d",&n);pans=0;
		memset(f,0,sizeof f);
		for(int i=1;i<=n;i++)
			G[i].clear();
		for(int i=1;i<n;i++){
			int u,v;scanf("%d%d",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		dfs_(1,0);
		printf("%d\n",(pans+mod)%mod);
	}
	
	return 0;
} 
