#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
vector<int> G[5010];
int inv[5010],fa[5010],f[5010][5010],g[5010],sum[5010],p[5010],n;
int qpow(int b,int p)
{
	int ret=1;
	while(p)
	{
		if(p&1) ret=ret*b%mod;
		b=b*b%mod;
		p>>=1;
	}
	return ret;
}
void dfs(int u,int fat)
{
	fa[u]=fat;
	int flag=0;
	for(auto v:G[u])
	{
		if(v==fat) continue;
		dfs(v,u);flag=1;
		sum[u]+=p[v];
		sum[u]%=mod;
	}
	for(auto v:G[u])
	{
		if(v==fat) continue;
		g[v]=p[v]*qpow(sum[u],mod-2)%mod;
		p[u]+=(p[v]+1)*p[v]%mod*qpow(sum[u],mod-2)%mod;
		p[u]%=mod;
	}
	if(!flag) p[u]=1;
}
void dfs2(int u)
{
	if(u!=1)
	{
		for(int i=0;i<=n;i++)
		{
			f[u][i]=f[fa[u]][i]*g[u]%mod;
			if(i) f[u][i]+=f[fa[u]][i-1]*(1-g[u]+mod)%mod;
		}
	}
	for(auto v:G[u]) if(v!=fa[u]) dfs2(v);
}
void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++) G[i].clear(),sum[i]=0;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs(1,0);
	f[1][0]=1;
	dfs2(1);
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
		ans=(ans+f[i][j]*j%mod)%mod;
	}
	cout<<ans<<'\n';
}
int hv[5010];
void dfs3(int u,int fat)
{
	fa[u]=fat;
	for(auto v:G[u])
	{
		if(v==fat) continue;
		dfs3(v,u);
	}
}
int ans1=0,vis1[5010],prob=1,sta,leg=0,tot[5010],len[5010];
void dfs4(int u)
{
	int nprob=0,cnt=0,sum=0,soncnt=0;
	for(auto v:G[u])
	{
		if(v==fa[u]) continue;
		dfs4(v);
		cnt+=sta>>(v-1)&1;
		sum+=len[v];
		soncnt++;
	}
	if(!soncnt)
	{
		len[u]=1;
		return;
	}
	if(cnt!=1)
	{
		leg=0;
		return;
	}
	for(auto v:G[u])
	{
		if(v==fa[u]) continue;
		if(sta>>(v-1)&1) prob=prob*len[v]%mod*qpow(sum,mod-2)%mod,len[u]=len[v]+1;
	}
}
void dfs5(int u,int now)
{
	tot[u]=now;
	for(auto v:G[u])
	{
		if(v!=fa[u])
		dfs5(v,now+!(sta>>(v-1)&1));
	}
}
void solve1()
{
	cin>>n;
	for(int i=1;i<=n;i++) G[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs3(1,0);
	ans1=0;
	for(sta=0;sta<(1<<n);sta+=2)
	{
		leg=prob=1;
		dfs4(1);
		if(leg)
		{
			dfs5(1,0);
			for(int i=1;i<=n;i++) cout<<(sta>>(i-1)&1)<<' ';
			cout<<'\n';
			for(int i=1;i<=n;i++) ans1+=(tot[i])%mod*prob%mod,ans1%=mod;
		}
	}
	cout<<ans1<<'\n';
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int id,t;
	cin>>id>>t;
	while(t--)
	{
		if(id<=5) solve1();
		else solve(); 
	}
}
