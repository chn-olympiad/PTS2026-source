#include<bits/stdc++.h>
using namespace std;
struct edg
{
	int u,v;
}e[10010];
int c,t,n,tot,head[5010],dep[5010],depest[5010],f[5010];
long long qw[5010],top[5010],js[5010],sum[5010],ans;
const long long mod=998244353;
long long qp(long long b)
{
	long long r=1,p=998244351;
	while(p)
	{
		if(p&1)
		{
			r=r*b%mod;
		}
		b=b*b%mod;
		p>>=1;
	}
	return r;
}
void add(int u,int v)
{
	e[++tot]=(edg){head[u],v};
	head[u]=tot;
	return;
}
void dfs1(int u,int fa)
{
	f[u]=fa;
	dep[u]=depest[u]=dep[fa]+1;
	js[u]=0;
	sum[u]=1;
	for(int i=head[u];i;i=e[i].u)
	{
		if(e[i].v==fa)
		{
			continue;
		}
		dfs1(e[i].v,u);
		sum[u]+=sum[e[i].v];
		js[u]+=top[e[i].v];
		depest[u]=max(depest[u],depest[e[i].v]);
	}
	top[u]=depest[u]-dep[u]+1;
	return;
}
void dfs2(int u)
{
	for(int i=head[u];i;i=e[i].u)
	{
		if(e[i].v==f[u])
		{
			continue;
		}
		qw[e[i].v]=qp(js[u])*(js[u]-top[e[i].v])%mod*sum[e[i].v]%mod;
		ans=(ans+qw[e[i].v])%mod;
		dfs2(e[i].v);
	}
	return;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	qw[1]=0;
	while(t--)
	{
		qw[0]=0;
		scanf("%d",&n);
		tot=0;
		for(int i=1;i<=n;++i)
		{
			head[i]=0;
		}
		for(int i=1,x,y;i<n;++i)
		{
			scanf("%d%d",&x,&y);
			add(x,y);
			add(y,x);
		}
		dfs1(1,0);
		dfs2(1);
		printf("%lld\n",ans);
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}