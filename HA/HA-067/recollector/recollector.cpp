#include<iostream>
#include<cstdio>
#include<algorithm>
#define ll long long
using namespace std;
const ll mod=998244353;
ll ans=0,per=0,anss=0;
int sum=0;
int head[5003];
ll si[5003];
ll tot[5003];
ll dep[5003];
ll q[5003];
int fa[5003];
int u=0;
int seed=0,sed;
struct edge{
	int to,ne;
}e[100005];
int c,t,n;
ll ksm(ll a,ll b)
{
	ll res=1;
	while(b)
	{
		if(b&1)
			res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void add(int x,int y)
{
	e[++sum]={y,head[x]};
	head[x]=sum;
}
void dfs(int x)
{
	si[x]=1;
	dep[x]=1;
	tot[x]=0;
	int res=0;
	int son=0;
	for(int i=head[x];i;i=e[i].ne)
	{
		int v=e[i].to;
		if(v==fa[x])
			continue;
		q[v]=sed%2;
		sed/=2;
		fa[v]=x;
		dfs(v);
		if(q[v]==1)
			res++,dep[x]=dep[v]+1;
		son++;
		tot[x]+=dep[v];
		si[x]+=si[v];
	}
	if(res!=1&&son)
		u=1;
}
void dfss(int x)
{
	if(q[x]==0&&x!=1)
		ans=(ans+si[x])%mod;
	if(q[x]==1)
		per=per*dep[x]%mod*ksm(tot[fa[x]],mod-2)%mod;
	for(int i=head[x];i;i=e[i].ne)
	{
		int v=e[i].to;
		if(v==fa[x])
			continue;
		dfss(v);
	}
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c>5)
	{
		while(t--)
			cout<<0<<endl;
		return 0;
	}
	while(t--)
	{
		sum=0;
		ans=0;
		anss=0;
		cin>>n;
		for(int i=1;i<=n;i++)
			head[i]=0;
		for(int i=1;i<=n;i++)
			dep[i]=si[i]=tot[i]=0;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		for(seed=0;seed<(1<<(n-1));seed++)
		{
			ans=0;
			per=1;
			u=0;
			sed=seed;
			dfs(1);
			if(u)
				continue;
			dfss(1);
			anss=(anss+ans*per%mod)%mod;
		}
		cout<<anss;
		putchar('\n');
	}
	return 0;
}
/*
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
*/
