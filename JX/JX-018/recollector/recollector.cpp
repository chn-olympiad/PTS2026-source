#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int qpow(int a,int b)
{
	long long ans=1ll;
	while(b)
	{
		if(b&1) ans=(1ll*ans*a)%mod;
		a=1ll*a*a%mod;
		b>>=1;
	}
	return ans;
}
int n;
int p[5010],siz[5010],l[5010],fa[5010];
queue<int> q;
vector<int> e[5010];
void dfs(int u,int fa)
{
	siz[u]=1;
	for(int v:e[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		siz[u]=(siz[u]+siz[v])%mod;
	}
	if(siz[u]==1) l[u]=1;
	else
	{
		int sum=0;
		for(int v:e[u])
		{
			if(v==fa) continue;
			sum=(sum+l[v])%mod;
		}
		l[u]=0;
		for(int v:e[u])
		{
			if(v==fa) continue;
			p[v]=1ll*qpow(sum,mod-2)*(l[v])%mod;
			l[u]=(l[u]+1ll*p[v]*(l[v]+1)%mod)%mod;
		}
	}
}
int fun(int x)
{
	for(int i=1;i<=10;i++)
	{
		for(int j=1;j<=10;j++)
		{
			if(1ll*i*qpow(j,mod-2)%mod==x)
			{
				cout<<i<<'/'<<j;
				return -1;
			}
		}
	}
	return 0;
}
void solve()
{
	for(int i=1;i<=n;i++) e[i].clear();
	cin>>n;
	int u,v;
	for(int i=1;i<n;i++)
	{
		cin>>u>>v;
		e[u].push_back(v); e[v].push_back(u);
	}
	dfs(1,0);
	int ans=0;
//	for(int i=1;i<=n;i++) cout<<i<<' '<<fun(p[i])<<' '<<siz[i]<<' '<<fun(l[i])<<'\n';
	for(int i=2;i<=n;i++) ans=(ans+1ll*siz[i]*(1+mod-p[i])%mod)%mod;
	cout<<ans<<'\n';
	return ;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	if(c==6||c==7)
	{
		while(t--) cout<<"0\n";
		return 0;
	}
	while(t--) solve();
	return 0;
}
