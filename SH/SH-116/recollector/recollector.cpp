#include<bits/stdc++.h>
using namespace std;

#define int long long

const int N=5000+5,mod=998244353;

bool st;
int c,t,n,dep[N],siz[N],dp[N][N],res[N];
int f[N][N],maxdep[N],inv[N],ff[N];
int aa[N];
vector<int> g[N];
inline int quickpow(int a,int b) {
	int res=1;
	while(b) {
		if(b&1) (res*=a)%=mod;
		b>>=1;(a*=a)%=mod;
	}return res;
}
inline void dfs(int u,int last) {
	siz[u]=1;dep[u]=dep[last]+1;f[u][0]=1;
	maxdep[u]=dep[u];int sum=0;
	if(g[u].size()==1&&g[u][0]==last) {
		dp[u][1]=1;
		return;
	}
	for(int i=1;i<=n;i++) f[u][i]=0;
	for(int i=0;i<g[u].size();i++) {
		int v=g[u][i];
		if(v==last) continue;
		dfs(v,u);
		maxdep[u]=max(maxdep[v],maxdep[u]);
		siz[u]+=siz[v];
		for(int j=sum;j>=0;j--) {
			for(int k=1;k<=maxdep[v]-dep[v]+1;k++)
				(f[u][j+k]+=f[u][j]*dp[v][k]%mod)%=mod;
            f[u][j]=0;
		}sum+=maxdep[v]-dep[v]+1;
	}for(int i=0;i<=sum;i++) aa[i]=f[u][i];
	for(int i=0;i<g[u].size();i++) {
		int v=g[u][i];
		if(v==last) continue;
		int temp=quickpow(dp[v][maxdep[v]-dep[v]+1],mod-2);
		for(int j=sum-(maxdep[v]-dep[v]+1);j>=0;j--) {
			ff[j]=(f[u][j+maxdep[v]-dep[v]+1]*temp)%mod;
			for(int k=1;k<=maxdep[v]-dep[v];k++) f[u][j+k]-=ff[j]*dp[v][k]%mod,f[u][j+k]%=mod;
		}
		sum-=maxdep[v]-dep[v]+1;for(int j=0;j<=sum;j++) f[u][j]=(ff[j]+mod)%mod;
		for(int j=1;j<=maxdep[v]-dep[v]+1;j++) {
			int p=0;
			for(int k=0;k<=sum;k++) (p+=f[u][k]*inv[k+j]%mod)%=mod;
			(res[u]+=(dp[v][j]*j%mod*p%mod)*(siz[u]-siz[v]-1)%mod)%=mod;
			(dp[u][j+1]+=dp[v][j]*j%mod*p%mod)%=mod;
		}
		sum+=maxdep[v]-dep[v]+1;
		memcpy(f[u],aa,sizeof(f[u]));
	}
}
bool ed;

signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	for(int i=1;i<=5000;i++) inv[i]=quickpow(i,mod-2);
	while(t--) {
		cin>>n;
		for(int i=1;i<=n;i++) {
			res[i]=0;
			g[i].clear();
			for(int j=1;j<=n;j++) dp[i][j]=0;
		}
		for(int i=1;i<n;i++) {
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);g[v].push_back(u);
		}
		dfs(1,0);
		int ans=0;
		for(int i=1;i<=n;i++) {
			ans+=res[i];ans%=mod;
		}cout<<ans<<'\n';
	}
	return 0;
}
