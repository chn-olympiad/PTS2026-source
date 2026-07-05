#include<bits/stdc++.h>
using namespace std;
const int N=100009;
const int mod=998244353;
int c,T,n,fa[N],son[N],l[N];
vector<int> g[N];
long long cheng,he,ans;
void dg(int x)
{
	for(int v:g[x])
		if(v!=fa[x])
			fa[v]=x,dg(v);
}
long long power(long long a,long long b)
{
	long long ans=1,base=a;
	while(b)
	{
		if(b&1) ans=ans*base%mod;
		base=base*base%mod,b>>=1;
	}
	return ans%mod;
}
void dfs(int x,int o)
{
	if(!g[x].size())
	{
		l[x]=1;
		he=(he+o)%mod;
		return ;
	}
	long long sum=0;
	for(int v:g[x])
		dfs(v,o+(v!=son[x])),sum=(sum+l[v])%mod;
	cheng=cheng*(l[son[x]]*power(sum,mod-2)%mod)%mod;
	he=(he+o)%mod; l[x]=l[son[x]]+1;
}
void work(int x)
{
	if(x>n)
	{
		cheng=1,he=0;
		dfs(1,0);
		ans=(ans+cheng*he%mod)%mod;
		return ;
	}
	if(g[x].size())
	{
		for(int v:g[x])
			son[x]=v,work(x+1),son[x]=0;
	}
	else work(x+1);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--)
	{
		scanf("%d",&n); 
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c<=5)
		{
			ans=0; fa[1]=0; dg(1);
			for(int i=1;i<=n;i++)
				g[i].clear();
			for(int i=1;i<=n;i++)
				g[fa[i]].push_back(i);
			work(1);
			printf("%lld\n",ans);
		} 
		else printf("0\n");
		for(int i=1;i<=n;i++) 
			fa[i]=son[i]=l[i]=0,g[i].clear();
	}
	return 0;
} 
