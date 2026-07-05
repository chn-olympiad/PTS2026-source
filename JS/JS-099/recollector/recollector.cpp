#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
int Subid,T,n,dep[5005],siz[5005],maxdep[5005],ng[5005],ng_tot;
ll ans=0,dp[5005][5005],dpl[5005][5005],dpr[5005][5005],t1[5005],t2[5005],tdp[5005],inv[5005];
vector<int> g[5005],s[5005];
ll qpow(int x,int y)
{
	if(!y) return 1;
	ll tmp=qpow(x,y>>1);
	if(y&1) return tmp*tmp%mod*x%mod;
	return tmp*tmp%mod;
}
inline void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;siz[u]=1;maxdep[u]=1;
	int all=0;
	if(g[u].size()==1&&fa!=0)
	{
		s[u].push_back(u);
		dp[u][u]=1;
		return ;
	}
	if(g[u].size()==2&&fa!=0)
	{
		for(auto v:g[u]) if(v!=fa)
		{
			dfs(v,u);siz[u]+=siz[v];maxdep[u]=max(maxdep[u],maxdep[v]+1);all+=maxdep[v];
			for(auto p:s[v]) s[u].push_back(p),dp[u][p]=dp[v][p];
		}
		return ;
	}
	for(auto v:g[u]) if(v!=fa)
	{
		dfs(v,u);siz[u]+=siz[v];maxdep[u]=max(maxdep[u],maxdep[v]+1);all+=maxdep[v];
		for(auto p:s[v]) s[u].push_back(p);ng[++ng_tot]=v;
	}
	ng_tot=0;
	for(auto v:g[u]) if(v!=fa) ng[++ng_tot]=v;
	for(int i=0;i<=ng_tot+1;i++) for(int j=0;j<=all;j++) dpl[i][j]=dpr[i][j]=0;
	dpl[0][0]=1;dpr[ng_tot+1][0]=1;
	for(int i=1,tmp=0;i<=ng_tot;i++)
	{
		int v=ng[i];tmp+=maxdep[v];t1[i]=tmp;
		for(auto p:s[v])
		{
			int val=dep[p]-dep[v]+1;
			for(int j=val;j<=tmp;j++) (dpl[i][j]+=dpl[i-1][j-val]*dp[v][p])%=mod;
		}
	}
	for(int i=ng_tot,tmp=0;i>=1;i--)
	{
		int v=ng[i];tmp+=maxdep[v];t2[i]=tmp;
		for(auto p:s[v])
		{
			int val=dep[p]-dep[v]+1;
			for(int j=val;j<=tmp;j++) (dpr[i][j]+=dpr[i+1][j-val]*dp[v][p])%=mod;
		}
	}
	for(int i=1;i<=ng_tot;i++)
	{
		int v=ng[i];
		for(int j=0;j<=all-maxdep[v];j++) tdp[j]=0;
		for(int x=0;x<=t1[i-1];x++) for(int y=0;y<=t2[i+1];y++) (tdp[x+y]+=dpl[i-1][x]*dpr[i+1][y])%=mod;
		for(auto p:s[v])
		{
			int val=dep[p]-dep[v]+1;
			for(int j=0;j<=all-maxdep[v];j++) (dp[u][p]+=dp[v][p]*val%mod*inv[j+val]%mod*tdp[j])%=mod;
			(ans+=dp[u][p]*(siz[u]-siz[v]-1))%=mod;
		}
	}
	return ;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=0;i<5005;i++) inv[i]=qpow(i,mod-2);
	scanf("%d%d",&Subid,&T);
	while(T--)
	{
		scanf("%d",&n);
		ans=0;
		for(int i=1;i<=n;i++) g[i].clear(),s[i].clear();
		memset(dp,0,sizeof(dp));
		for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),g[u].push_back(v),g[v].push_back(u);
		dfs(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}
/*
wo chang chang zhui yi guo qv.

wuo gai zai na li ting liu, wo wen wo zi ji.
*/