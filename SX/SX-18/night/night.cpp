#include<bits/stdc++.h>
using namespace std;
const int N=1e4+10;
long long c,t,n,m,lia,lib,mm,nn,z[N],oy,b[N];
struct link{
	long long data,df,dt;
}a[N];
void cut(int s)
{
	a[a[s].df].dt=a[s].dt;
	a[a[s].dt].df=a[s].df;
}
void add(int s)
{
	a[a[s].df].dt=s;
	a[a[s].dt].df=s;
}
void dfs(int now)
{
	if(now<=m)
	{
		for(int i=a[0].dt,j=1;i!=N-1;i=a[i].dt,j++)
		{
			if(a[i].data!=b[j])
				return;
		}
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)
			printf("%lld",z[i]);
		printf("\n");
		oy=1;
		return;
	}
	int as,bs;
	as=a[0].dt;
	cut(a[0].dt);
	bs=a[0].dt;
	cut(a[0].dt);
	a[++nn].df=a[N-1].df;
	a[nn].data=a[as].data^a[bs].data;
	a[a[N-1].df].dt=nn;
	a[nn].dt=N-1;
	a[N-1].df=nn;
	z[n-now]=1;
	dfs(now-1);
	a[a[nn].df].dt=N-1;
	a[N-1].df=a[nn].df;
	add(as);
	add(bs);
	as=a[N-1].df;
	cut(as);
	bs=a[N-1].dt;
	cut(bs);
	a[++nn].df=0;
	a[nn].data=a[as].data^a[bs].data;
	a[a[0].dt].df=nn;
	a[nn].dt=a[0].dt;
	a[0].dt=nn;
	z[n-now]=2;
	dfs(now-1);
	a[a[nn].dt].df=0;
	a[0].dt=a[nn].dt;
	add(as);
	add(bs);
}
void solve()
{
	oy=0;
	scanf("%lld%lld",&n,&m);
	if(m==1)
	{
		lib=0;
		for(int j=1;j<=n;j++)
		{
			scanf("%lld",&lia);
			lib^=lia;
		}
		scanf("%lld",&lia);
		if(lia==lib)
		{
			printf("Yes\n");
			for(int i=n;i>m;i--)
				printf("1 ");
			printf("\n");
		}
		else
			printf("No\n");
		return;
	}
	a[0].dt=1;
	a[N-1].df=n;
	a[1].df=0;
	a[n].dt=N-1;
	scanf("%lld",&a[1].data);
	for(int i=2;i<=n;i++)
	{
		scanf("%lld",&a[i].data);
		a[i].df=i-1;
		a[i-1].dt=i;
	}
	for(int i=1;i<=m;i++)
		scanf("%lld",&b[i]);
	nn=n;
	dfs(n);
	if(!oy)
		printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);

	scanf("%lld%lld",&c,&t);
	for(int i=1;i<=t;i++)
		solve();

	return 0;
}