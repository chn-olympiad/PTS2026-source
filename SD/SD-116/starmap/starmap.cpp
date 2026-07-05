#include <bits/stdc++.h>
#include "starmap.h"
#define N 5010
#define ll long long
int C,T,n,k,p,top,ans;
int e[N][N],as[N],d[N];
std::vector<int> b[N];
int get(int i) {int cnt=0;while (i) cnt+=(i&1),i>>=1;return cnt;}
void dfs(int x,int s)
{
	if (s>p) return;
	if (x>=top)
	{
		int cnt=0;
		for (int i=1;i<=n;i++) for (int j=i+1;j<=n;j++) cnt+=e[i][j];
//		for (int i=0;i<top;i++) if (d[i]) std::cout << i << ' ';
//		std::cout << '\n';
//		for (int i=1;i<=n;i++)
//		{
//			for (int j=1;j<=n;j++) std::cout << e[i][j] << ' ';
//			std::cout << '\n';
//		}
		if (cnt>ans)
		{
			ans=cnt;
			for (int i=0;i<top;i++) as[i]=d[i];
		}
		return;
	}
	int cnt=0;
	for (int i=0;i<k;i++) for (int j=i+1;j<k;j++) cnt+=e[b[x][i]][b[x][j]];
	d[x]=0;
	dfs(x+1,s);
	if (cnt>((k*(k-1))>>1)) return;
	for (int i=0;i<k;i++) for (int j=0;j<k;j++) if (i!=j) e[b[x][i]][b[x][j]]^=1;
	d[x]=1;
	dfs(x+1,s+1);
	for (int i=0;i<k;i++) for (int j=0;j<k;j++) if (i!=j) e[b[x][i]][b[x][j]]^=1;
	d[x]=0;
}
void init(int c,int t) {C=c;T=t;}
void starmap(int _n,int m,int _k,int _p,std::vector<int> u,std::vector<int> v)
{
	n=_n;k=_k;p=_p;
	memset(e,0,sizeof(e));
	memset(d,0,sizeof(d));
	int cnt=0;
	for (int i=0;i<m;i++)
	{
		if (!e[u[i]][v[i]]) cnt++;
		e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	}
	if (C>2)
	{
		ans=cnt+((n*(n-1)>>1)-cnt)/k*k;
		report(ans);
		return;
	}
	top=0;
	for (int i=0;i<(1<<n);i++)
		if (get(i)==k)
		{
			for (int _i=i,j=0;_i;_i>>=1,j++) if (_i&1) b[top].push_back(j+1);
			++top;
		}
	ans=0;
	dfs(0,0);
//	std::cout << "ans " << ans << '\n';
	report(ans);
	for (int i=0;i<top;i++)
	{
		if (!as[i]) continue;
//		for (int j=0;j<k;j++) std::cout<< b[i][j]<< ' ';
//		std::cout << '\n';
		invert(b[i]);
	}
}

