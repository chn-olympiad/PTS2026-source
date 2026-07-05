#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
long long c,t,n,tt;
long long g[5010],f[5010],l[5010],r[5010],p[5010],fa[5010],shen[5010],da[5010];
struct w{
	long long x,y;
}a[10100];
long long mi(long long x,long long y)
{
	long long s=1;
	while(y)
	{
		if(y%2)s=s*x%mod;
		x=x*x%mod;
		y=y/2;
	}
	return s;
}
void ww(long long die,long long ye)
{
	da[die]=1;
	fa[die]=ye;
	l[die]=1;
	for(long long i=g[die];i;i=a[i].y)
	if(a[i].x!=ye)
	{
		shen[a[i].x]=shen[die]+1;
		ww(a[i].x,die);
		da[die]+=da[a[i].x];
		r[die]=(r[die]+l[a[i].x])%mod;
	}
	long long s=0;
	for(long long i=g[die];i;i=a[i].y)
	if(a[i].x!=ye&&s<da[a[i].x])
	{
		s=da[a[i].x];
		l[die]=l[a[i].x]+1;
	}
}
void www(long long die,long long ye)
{
	for(long long i=g[die];i;i=a[i].y)
	if(a[i].x!=ye)
	{
		long long y=a[i].x;
		f[y]=(r[die]*l[y]%mod*(f[die]+1)%mod+r[die]*(p[die]-l[y])%mod*f[die]%mod)%mod;
	//	cout<<"-------"<<<<endl;
		//cout<<p[die]<<" "<<l[y]<<" "<<die<<" "<<1<<endl;
		//cout<<p[die]<<" "<<p[die]-l[y]<<" "<<die<<" "<<0<<endl;
		www(y,die);
	}
}
main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--)
	{
		tt=0;
		memset(g,0,sizeof(g));
		memset(r,0,sizeof(r));
		scanf("%lld",&n);
		for(long long i=1;i<n;i++)
		{
			long long x,y;
			scanf("%lld%lld",&x,&y);
			
			a[++tt].x=x;
			a[tt].y=g[y];
			g[y]=tt;
			
			a[++tt].x=y;
			a[tt].y=g[x];
			g[x]=tt;
		}
		ww(1,1);
		for(long long i=1;i<=n;i++)
		{
			p[i]=r[i];
			r[i]=mi(r[i],mod-2);
		}
		www(1,1);
		long long s=0;
		for(long long i=1;i<=n;i++)
		{
			s=(s+(shen[i]-f[i]+mod)%mod)%mod;
		}
		printf("%lld\n",s);
	}
}
/*
0 2
8
1 2
1 3    
2 4
2 5
2 6
5 7
3 8

5
1 2
1 3
2 4
2 5
*/
