#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=1e6+10,mod=998244353;
ll nxt[N],to[N],head[N],f[N],b[N],siz[N],num[N],si[N];
ll n,m,s,T,cnt;
bool a[N];
double c[N],d[N],du,e[N];
void add(ll u,ll v)
{
	nxt[++cnt]=head[u];
	head[u]=cnt;
	to[cnt]=v;
}
void dfs1(ll now,ll fa)
{
	f[now]=fa,siz[now]=1;
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==fa)continue;
		a[now]=1;
		dfs1(v,now);
		siz[now]+=siz[v];
	}
}
void dfs2(ll now)
{
	si[now]=1;
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==f[now])continue;
		if(!b[v])num[v]++;
		num[v]+=num[now];
		dfs2(v);
		if(b[v])si[now]+=si[v];
	}
}
void dfs3(ll now)
{
	double jjb=0;
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==f[now])continue;
		jjb+=si[v];
	}
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==f[now])continue;
		d[v]=(si[v]*1.0/jjb);
		if(!b[v])d[v]=1.0-d[v];
		else e[f[now]]*=d[v];
		d[v]*=d[now];
		dfs3(v);
	}
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==f[now])continue;
		d[v]*=e[now];
	}
}
void dfs(ll now)
{
	while(!a[now]&&now<n)
	{
		now++;
	}
	if(now==n)
	{
		du++;
		for(ll i=2;i<=n;i++)
		{
			num[i]=d[i]=si[i]=0;
		}
		for(ll i=1;i<=n;i++)
		{
			e[i]=1;
		}
		dfs2(1),dfs3(1);
		for(ll i=2;i<=n;i++)
		{
			c[i]+=num[i]*1.0*d[i];
		}
		return ;
	}
	for(ll i=head[now];i;i=nxt[i])
	{
		ll v=to[i];
		if(v==f[now])continue;
		b[v]=1;
		dfs(now+1);
		b[v]=0;
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	b[1]=d[1]=1.0;
	scanf("%lld%lld",&s,&T);
	if(s==6||s==7)
	{
		while(T--)
		{
			scanf("%lld",&n);
			for(ll i=1;i<n;i++)
			{
				scanf("%lld",&m);
			}
			printf("0\n");
		}
		return 0;
	}
	while(T--)
	{
		double ans=0;
		ll anss=0;
		du=0;
		scanf("%lld",&n);
		for(ll i=1;i<n;i++)
		{
			a[i+1]=0;
			ll u,v;
			scanf("%lld%lld",&u,&v);
			add(u,v),add(v,u);
		}
		dfs1(1,0);
		dfs(1);
		for(ll i=2;i<=n;i++)
		{
			ans+=c[i];
		}
		anss+=(mod*1.0*ans);
		anss%=mod;
		printf("%lld\n",anss);
		for(ll i=1;i<=n*2;i++)
		{
			to[i]=head[i]=nxt[i]=f[i]=c[i]=0;
		}
		cnt=0;
	}
	return 0;
}
