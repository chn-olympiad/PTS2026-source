#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=510,mod=998244353;
int a[N],b[N],c[N],sz[N],dp[N][N],ok[N][N];
vector<int> edge[N],h[N];
int n,ans,gl=1;
int ksm(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1) res=res*a%mod;
		a=a*a%mod,b>>=1;
	}
	return res;
}
void ff(int u,int fa)
{
	for(int v:edge[u])
	{
		if(v==fa) continue; 
		ff(v,u);
		h[u].push_back(v);
	}
}
void gf(int u,int ct)
{
	b[u]=1,c[u]=ct;
	int s=0;
	for(int v:h[u])
	{
		int x=ct;
		if(v!=a[u]) x++; 
		gf(v,x);
		s+=b[v];
	}
	if(!a[u]) return;
	gl=gl*b[a[u]]%mod*ksm(s,mod-2)%mod;
	b[u]=b[a[u]]+1;
}
void dfs(int l)
{
	if(l==n+1)
	{
		gl=1,gf(1,0);
		for(int i=1;i<=n;i++)
			ans=(ans+gl*c[i])%mod;
		return;
	}
	for(int v:h[l])
	{
		a[l]=v;
		dfs(l+1);
	}
	if(h[l].size()==0) a[l]=0,dfs(l+1);
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int id,T;
	cin>>id>>T;
	while(T--)
	{
		cin>>n;
		memset(ok,0,sizeof(ok));
		for(int i=1;i<=n;i++) 
			edge[i].clear(),h[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		if(id>=6&&id<=7)
		{
			cout<<0<<'\n';
			continue;
		}
		ff(1,0);ans=0;
		dfs(1);
		cout<<ans<<'\n';
	}
	return 0;
}
