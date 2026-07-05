#include<bits/stdc++.h>
using namespace std;
const long long N=5e3+11,mod=998244353;
long long head[N],aa,dan,len[N],sum[N],nx[N],r[N],n,f[N];
struct zyx{
	long long v,s;
}a[N*2];
inline void ls(long long u,long long v)
{
	a[++aa].v=v,a[aa].s=head[u];
	head[u]=aa;
	return;
}
long long ksm(long long a,long long b)
{
	long long ans=1;
	while(b)
	{
		if(b&1)
			ans=ans*a%mod;
		a=a*a%mod;
		b=b>>1;
	}
	return ans;
}
inline void dfs(long long u,long long ff)
{
	f[u]=ff;
	long long v;
	sum[u]=0;
	for(long long i=head[u]; i; i=a[i].s)
	{
		v=a[i].v;
		if(v==ff)
			continue;
		dfs(v,u);
		sum[u]=(sum[u]+len[v])%mod;
		r[u]++;
	}
	len[u]=1;
	for(long long i=head[u]; i; i=a[i].s)
	{
		v=a[i].v;
		if(v==ff)
			continue;
		len[u]=(len[u]+len[v]*ksm(sum[u],mod-2)%mod*len[v]%mod)%mod;
	}
	return;
}
inline void dfss(long long u,long long ff,long long ans)
{
	dan=(dan+ans)%mod;
	long long v;
	for(long long i=head[u]; i; i=a[i].s)
	{
		v=a[i].v;
		if(v==ff)
			continue;
		dfss(v,u,(ans+(sum[u]-len[v]+mod)%mod*ksm(sum[u],mod-2)%mod)%mod);
	}
	return;
}
inline void cal(int u,int ff)
{
	int v;
	len[u]=1;
	sum[u]=0;
	for(int i=head[u]; i; i=a[i].s)
	{
		v=a[i].v;
		if(v==ff)
			continue;
		cal(v,u);
		sum[u]=(sum[u]+len[v])%mod;
		len[u]=len[v]+1;
	}
	if(r[u]>1)
		len[u]=len[nx[u]]+1;
}
inline void cacl(int u,int ff)
{
	int v;
	for(int i=head[u]; i; i=a[i].s)
	{
		v=a[i].v;
		if(v==ff)
			continue;
		cacl(v,u);

	}
}
inline void dfsss(int x)
{
	int v;
	if(x>n)
		cal(1,1),dfss(1,1,0);
	if(r[x]>1)
		for(int i=head[x]; i; i=a[i].s)
		{
			v=a[i].v;
			if(v==f[x])
				continue;
			nx[x]=v;
			dfsss(x+1);
		}
	else
		dfsss(x+1);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	long long ID,T,u,v;
	cin>>ID>>T;
	// cout<<35*ksm(6,mod-2)%mod<<endl;
	// if(ID>10 || (6<=ID && ID<=7))
		while(T--)
		{
			dan=aa=0;
			memset(head,0,sizeof(head));
			cin>>n;
			for(long long i=1; i<n; i++)
			{
				scanf("%lld%lld",&u,&v);
				ls(u,v),ls(v,u);
			}	
			dfs(1,1);
			dfss(1,1,0);
			printf("%lld\n",dan);
		}
	// else
	// 	while(T--)
	// 	{
	// 		dan=aa=0;
	// 		memset(head,0,sizeof(head));
	// 		memset(r,0,sizeof(r));
	// 		cin>>n;
	// 		for(long long i=1; i<n; i++)
	// 		{
	// 			nx[i]=-1;
	// 			scanf("%lld%lld",&u,&v);
	// 			ls(u,v),ls(v,u);
	// 		}
	// 		nx[n]=-1;
	// 		dfs(1,1);
	// 		dfsss(1);
	// 		printf("%lld\n",dan);
	// 	}
	return 0;
}
/*

8:30++
8:49+
9:13-+
9:17-
10:07--
10:20++
11:43--
~
12:48- --

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

8/3
117/20

*/