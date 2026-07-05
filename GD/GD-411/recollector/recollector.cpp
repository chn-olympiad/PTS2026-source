#include <bits/stdc++.h>
using namespace std;

const int N = 5010;
const int inf = 998244353;
int h[N],e[N],ne[N],idx;
void add(int a,int b){e[idx]=b,ne[idx]=h[a],h[a]=idx++;}
int n;
long long fa[N],le[N],bg[N],sz[N],bn[N];
void dfs(int u,int f)
{
	fa[u]=f;
	bool ft=1;sz[u]=1;
	for(int i=h[u];i!=-1;i=ne[i])
	{
		if(e[i]!=f) dfs(e[i],u),sz[u]+=sz[e[i]],ft=0;
	}
	le[u]=ft;
}
long long lk[N];
void cntl(int u,int f)
{
	lk[u]=1LL;
	for(int i=h[u];i!=-1;i=ne[i])
	{
		if(e[i]==f) continue;
		cntl(e[i],u);
	}
	lk[u]+=lk[bn[u]];
}
long long gcd(long long a,long long b)
{
	return (b==0?a:gcd(b,a%b));
}
long long pw(long long a,long long b)
{
	long long sum=1;
	while(b)
	{
		if(b&1) sum=sum*a%inf;
		a=a*a%inf;
		b>>=1;
	}
	return sum;
}
long long ans=0;
void count()
{
	cntl(1,1);//cout<<"asdf";
	long long cnt=0;
	for(int i=2;i<=n;i++)
	{
		if(!bg[i]) cnt+=sz[i];
	}//cout<<cnt;
	long long tm=1,dl=1;
	for(int i=1;i<=n;i++)
	{
		long long sum=0;
		if(le[i]) continue;
		for(int j=h[i];j!=-1;j=ne[j])if(e[j]!=fa[i]) sum+=lk[e[j]];
		dl*=sum;
		tm*=lk[bn[i]];//cout<<endl<<i<<" "<<bn[i]<<" "<<lk[bn[i]]<<endl;
		long long gd=gcd(dl,tm);
		dl/=gd;tm/=gd;
	}
//	cout<<dl<<" "<<tm<<endl;
	ans=(ans+cnt*tm%inf*pw(dl,inf-2)%inf)%inf;
}
void bas(int u)
{
	if(u==n+1)
	{
		count();
		return;
	}
	if(le[u]) 
	{
		bas(u+1);
		return;
	}
	for(int i=h[u];i!=-1;i=ne[i])
	{
		if(e[i]==fa[u]) continue;
		bg[e[i]]=1;bn[u]=e[i];
		bas(u+1);
		bg[e[i]]=0;
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cout<<gcd(1,1)<<endl<<gcd(2,1)<<endl<<gcd(7,4)<<endl<<gcd(4,12);
	int tt,cc;
	scanf("%d%d",&cc,&tt);
	while(tt--)
	{
		scanf("%d",&n);
		memset(h,-1,sizeof h);
		int ff=1;
		for(int i=1;i<=n-1;i++)
		{
			int a,b;
			scanf("%d%d",&a,&b);
			add(a,b);add(b,a);
			if(a!=i || b!=i+1) ff=0;
		}
		if(ff)
		{
			puts("0");
			continue;
		}
		dfs(1,1);
		bas(1);
		printf("%lld\n",ans);
		ans=0;
		memset(lk,0,sizeof lk);
		memset(bn,0,sizeof bn);
		memset(le,0,sizeof le);
		memset(bg,0,sizeof bg);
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
*/
