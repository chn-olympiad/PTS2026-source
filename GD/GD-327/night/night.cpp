#include<bits/stdc++.h>
#include<time.h>
#define LL long long
#define rep(i,a,b,g) for(LL i=a;i<=b;i+=g)
using namespace std;
LL n,m,a[310],b[310],f[310];
list<LL>g;
LL cgtim;
bool dfs(LL x)
{
	if((double)(clock()-cgtim)/CLOCKS_PER_SEC>0.9)
	{
		return 0;
	}
	if(x==n-m+1)
	{
		g.clear();
		rep(i,1,n,1)g.push_back(a[i]);
		LL tt1,tt2;
		rep(i,1,n-m,1)
		{
			if(f[i]==1)
			{
				tt1=g.front();
				g.pop_front();
				tt2=g.front();
				g.pop_front();
				g.push_back(tt1^tt2);
			}
			else
			{
				tt1=g.back();
				g.pop_back();
				tt2=g.back();
				g.pop_back();
				g.push_front(tt1^tt2);
			}
		}
		rep(i,1,m,1)
		{
			tt1=g.front();
			g.pop_front();
			if(tt1!=b[i])return 0;
		}
		puts("Yes");
		rep(i,1,n-m,1)
		{
			printf("%lld ",f[i]);
		}
		puts("");
		return 1;
	}
	f[x]=1;
	if(dfs(x+1))return 1;
	f[x]=2;
	if(dfs(x+1))return 1;
	return 0;
}
void sol()
{
	scanf("%lld%lld",&n,&m);
	rep(i,1,n,1)scanf("%lld",&a[i]);
	rep(i,1,m,1)scanf("%lld",&b[i]);
	if(dfs(1))
	{
		return;
	}
	puts("No");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cgtim=clock();
	LL T;
	scanf("%lld",&T);
	scanf("%lld",&T);
	while(T--)sol();
	return 0;
}
