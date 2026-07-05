#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
int is[501][501];
int a[501],b[501],cnt,kt,mx,nt;
vector<int>ans[200010];
void calc()
{
	int ans=0;
	for(int i=1;i<kt;i++) for(int j=i+1;j<=kt;j++)
	{
		ans-=is[a[i]][a[j]];
	}
	if(ans>mx)
	{
		mx=ans;
		for(int i=1;i<=kt;i++) b[i]=a[i];
	}
}
void dfs(int x,int p)
{
	if(x==nt+1) return calc();
	if(p!=kt) a[p+1]=x,dfs(x+1,p+1);
	if(nt-x+1>kt-p) dfs(x+1,p);
}
void init(int c, int t)
{
	c=1;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	kt=k;nt=n;
	for(int i=1;i<n;i++) for(int j=i+1;j<=n;j++) is[i][j]=-1;
	for(int i=0;i<m;i++)
	{
		int x=u[i],y=v[i];
		if(x>y) swap(x,y);
		is[x][y]=1;
	}
	while(p--)
	{
		mx=0;
		dfs(1,0);
		if(mx<=0) break;
		m+=mx;
		for(int i=1;i<k;i++) for(int j=i+1;j<=k;j++)
		{
			is[b[i]][b[j]]*=-1;
		}
		++cnt;
	}
	report(m);
	while(cnt--) invert(ans[cnt+1]),ans[cnt+1].clear();
}