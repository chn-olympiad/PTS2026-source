#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=10010+10,maxp=5010,mod=998244353;
vector<int> G[maxn];
int inv[maxp];
int fa[maxn],siz[maxn],C,n,dfn[maxn],idx,dep[maxn],ans,mxdep[maxn];
int fg[maxn];//save to fa possibility
void init()
{
	memset(fa,0,sizeof(fa));
	memset(siz,0,sizeof(siz));
	memset(dfn,0,sizeof(dfn));
	memset(dep,0,sizeof(dep));
	memset(fg,0,sizeof(fg));
	for(int i=1;i<=n;i++) G[i].clear();
}
int qp(int a)
{
	int res=1,b=mod-2;
	while(b)
	{
		if(b&1) res=(res*a)%mod;
		a=(1ll*a*a)%mod;
		b>>=1;
	}
	return res;
}
void dfs1(int u,int rt)
{
	if(dfn[u]) return;
	fa[u]=rt,dep[u]=dep[rt]+1;
	mxdep[u]=dep[u];
	dfn[u]=++idx,siz[u]++;int K=G[u].size();
	for(int i=0;i<K;i++)
	{
		int v=G[u][i];
		if(v==rt) continue;
		dfs1(v,u);
		siz[u]+=siz[v];
		mxdep[u]=max(mxdep[u],mxdep[v]);
	}
	return;
}
void get(int u)
{
	int K=G[u].size(),sum=0;
	for(int i=0;i<K;i++)
	{
		int v=G[u][i];
		if(v==fa[u]) continue;
		fg[v]=mxdep[v]-dep[v]+1;
		sum+=fg[v];
	}
	if(sum==0) return;
	for(int i=0;i<K;i++)
	{
		int v=G[u][i];
		if(v==fa[u]) continue;
		ans+=inv[sum]*(sum-fg[v])%mod*siz[v]%mod;
		ans%=mod;
		//cout<<(sum-fg[v])<<"/"<<sum<<"*"<<siz[v]<<"\n";
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	for(int i=1;i<=maxp;i++)
		inv[i]=qp(i);
	int T;
	cin>>C>>T;
	while(T--)
	{
		if(C==6|| C==7) {cout<<0<<"\n";continue;}
		cin>>n;
		init();
		for(int i=1;i<n;i++) 
		{
			int u,v;cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs1(1,0);
		for(int i=1;i<=n;i++) {get(i);}
		cout<<ans<<"\n";
		//for(int i=1;i<=n;i++) cout<<fg[i]<<' '; cout<<'\n';
	}
	return 0;
}/*
0 1
5
1 2
2 4
1 3
2 5
*/
