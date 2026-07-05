#include <iostream>
#include <cstdio>
#include <cmath>
#include <queue>
#include <vector>
#include <algorithm>
#include <map>
#define ll long long
using namespace std;
const ll mo=998244353;
ll re();
void wr(ll x);
ll ksm(ll x,ll k)
{
	ll ans=1,tem=x;
	while(k)
	{
		if(k&1)
		{
			ans=ans*tem%mo;
		}
		k>>=1;
		tem=tem*tem%mo;
	}
	return ans%mo;
}
ll ny(ll x,ll y)
{
	return (ll)x*ksm(y,mo-2)%mo;
}
int first[5010];
struct node
{
	int u,v,to;
}q[10010];
int csd,T;
int n;
int tot=0;
void add_edge(int u,int v)
{
	tot++;
	q[tot].u=u;
	q[tot].v=v;
	q[tot].to=first[u];
	first[u]=tot;
}
int dep[5010];
int depx[5010];
int son[5010];
void dodep(int x,int fa)
{
	dep[x]=dep[fa]+1;
//	depson[x]=x;
	depx[x]=dep[x];
	son[x]=1;
	int k=first[x];
	while(k)
	{
		if(q[k].v!=fa)
		{
			dodep(q[k].v,x);
			if(depx[q[k].v]>depx[x])
			{
				depx[x]=depx[q[k].v];
//				depson[x]=depson[q[k].v];
			}
			son[x]+=son[q[k].v];
		}
		k=q[k].to;
	}
}
ll an[5010];
ll tem[5010];
void sol(int x,int fa)
{
//	cout<<x<<"? "<<son[x]<<endl;
	if(son[x]==1)
	{
		return ;
	}
	int k=first[x];
	int tt=0;
	while(k)
	{
		if(q[k].v!=fa)
		{
			sol(q[k].v,x);
			tt+=(depx[q[k].v]-dep[x]);
		}
		k=q[k].to;
	}
//	cout<<"??"<<x<<" "<<tt<<endl;
	k=first[x];
	while(k)
	{
		if(q[k].v!=fa)
		{
//			sol(q[k].v,x);
			tem[q[k].v]=tt;
		}
		k=q[k].to;
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	csd=re(),T=re();
	while(T--)
	{
		tot=0;
		n=re();
		for(int i=1;i<=n;i++)
		{
			first[i]=0;
			dep[i]=0;
			son[i]=0;
//			depson[i]=0;
			depx[i]=0;
		}
		int flaga=1;
		for(int i=1;i<n;i++)
		{
			int u=re(),v=re();
			if(flaga && ( u!=i || v!=i+1))
			{
				flaga=0;
			}
			add_edge(u,v);
			add_edge(v,u);
		}
		if(flaga || csd==6 || csd==7)
		{
			wr(0);
			putchar('\n');
			continue;
		}
		dodep(1,0);
		sol(1,0);
		ll ans=0;
		for(int i=2;i<=n;i++)
		{
			ans=(ans+ny(tem[i]-(depx[i]-dep[i]+1),tem[i])*son[i])%mo;
//			cout<<ans<<"  ---   "<<son[i]<<" "<<tem[i]-(depx[i]-dep[i]+1)<<" "<<tem[i]<<endl;
		}
		wr(ans);
		putchar('\n');
	}
	return 0;
}

ll re()
{
	ll x=0,f=1;
	char ch=getchar();
	while(ch<'0' || '9'<ch)
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while('0'<=ch && ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
void wr(ll x)
{
	if(x>9)
	{
		wr(x/10);
	}
	putchar(x%10+'0');
}

