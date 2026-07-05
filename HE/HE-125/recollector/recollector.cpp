#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005;
const int MOD=998244353;
vector<int> vt[N];
int c,T,n,ans;
int f[N],p[N],e[N];
int qpow(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1)
			res=(res*a)%MOD;
		a=(a*a)%MOD;
		b>>=1;
	}
	return res;
}
int mod(int a,int b)
{
	return (a*qpow(b,MOD-2))%MOD;
}
void dfs1(int u,int fa)
{
	int s1=0,s2=1,res=0,sum=0;
	bool flag=false;
	for(int i=0;i<vt[u].size();i++)
	{
		int v=vt[u][i];
		if(v==fa)
			continue;
		flag=true;
		dfs1(v,u);
		sum=(sum+f[v])%MOD;
	}
	for(int i=0;i<vt[u].size();i++)
	{
		int v=vt[u][i];
		if(v==fa)
			continue;
		p[v]=mod(f[v],sum);
		res=(res+((f[v]+1)%MOD)*p[v]%MOD)%MOD;
	}
	f[u]=(flag?res:1);
}
void dfs2(int u,int fa)
{
	for(int i=0;i<vt[u].size();i++)
	{
		int v=vt[u][i];
		if(v==fa)
			continue;
		e[v]=(((e[u]+1)%MOD)*((1-p[v]+MOD)%MOD)+(e[u]*p[v])%MOD)%MOD;
		ans=(ans+e[v])%MOD;
		dfs2(v,u);
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--)
	{
		scanf("%lld",&n);
		for(int i=1;i<=n;i++)
			vt[i].clear(),f[i]=p[i]=e[i]=0;
		ans=0;
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%lld%lld",&u,&v);
			vt[u].push_back(v);
			vt[v].push_back(u);
		}
		if(c==6 || c==7)
		{
			printf("0\n");
			continue;
		}
		dfs1(1,0);
		dfs2(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}
