#include "starmap.h"
#include<bits/stdc++.h>
#define file(NAME)\
	freopen(NAME".in","r",stdin);\
	freopen(NAME".out","w",stdout);
#define ll long long
#define rep(i,x,y) for(int i=x,y_=y;i<=y_;i++)
#define per(i,x,y) for(int i=y,x_=x;i>=x_;i--)
using namespace std;

void init(int c,int t)
{
	return;
}
const int N=505;
int a[N][N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	rep(i,1,n) rep(j,i+1,n) a[i][j]=0;
	rep(i,0,m-1) a[u[i]][v[i]]=1;
	if(k==3)
	{
		report(n*(n-1)/2-((n*(n-1)/2-m)&1));
		rep(i,1,n)
		{
			int o=0;
			rep(j,i+1,n)
			{
				if(a[i][j]) continue;
				if(o==0) o=j;
				else invert(vector<int>{o,i,j}),o=0;
			}
			if(o&&o!=n) invert(vector<int>{o,i,n});
		}
		int k=0;
		rep(i,1,n-1)
		{
			if(a[i][n]) continue;
			if(k==0) k=i;
			else invert(vector<int>{k,n,i}),k=0;
		}
		return;
	}
}