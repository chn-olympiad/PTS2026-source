#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
int hd[505],cnt,ans,g[1005],tot,len,af[1005];
vector<int> f[1005];
struct T{ int to,nxt;}e[250005];
bool b[505][505],bz[1005];
void init(int c, int t){ return;}
vector<int> chg(int z,int n)
{
	vector<int> res;
	res.clear();
	for(int i=1;i<=n;i++)
	{ if(z&(1<<(n-i))) res.push_back(i);}
	return res;
}
void insert(int z,int n)
{
	int res=0,a[505],hd=0;
	for(int i=1;i<=n;i++)
	{ if(z&(1<<(n-i))) a[++hd]=i;}
	for(int i=1;i<=hd;i++)
	{
		for(int j=i+1;j<=hd;j++)
		{
			b[a[i]][a[j]]=!b[a[i]][a[j]];
			b[a[j]][a[i]]=!b[a[j]][a[i]];
		}
	}
}
bool check(int z,int n)
{
	int res=0,a[n+5],hd=0;
	for(int i=1;i<=n;i++)
	{ if(z&(1<<(n-i))) a[++hd]=i;}
	for(int i=1;i<=hd;i++)
	{
		for(int j=i+1;j<=hd;j++) res+=(b[a[i]][a[j]]);
	}
	return (res<hd*(hd-1)/2);
}
void dfs(int x,int m,int n)
{
	if(x>m)
	{
		int res=0;
		for(int i=1;i<=n;i++)
		{ for(int j=i+1;j<=n;j++) res+=(b[i][j]);}
		if(ans<res)
		{
			ans=res,len=m;
			for(int i=1;i<=m;i++) f[i]=chg(af[i],n);
		}
		return ;
	}
	for(int i=1;i<=tot;i++)
	{
		if(!bz[i]&&check(g[i],n))
		{
			bz[i]=1,af[x]=g[i],insert(g[i],n);
			dfs(x+1,m,n),bz[i]=0;
		}
	}
	int res=0;
	for(int i=1;i<=n;i++)
	{ for(int j=i+1;j<=n;j++) res+=(b[i][j]);}
	if(ans<res)
	{
		ans=res,len=x-1;
		for(int i=1;i<x;i++) f[i]=chg(af[i],n);
	}
}
void dfss(int x,int n,int l,int y,int z)
{
	if(x>n)
	{
		if(y==l) g[++tot]=z;
		return ;
	}
	if(y<l) dfss(x+1,n,l,y+1,z*2+1);
	dfss(x+1,n,l,y,z*2);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v)
{
	for(int i=1;i<=n;i++) hd[i]=bz[i]=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++) b[i][j]=0;
	}
	cnt=tot=ans=0;
	for(int i=0;i<m;i++) b[u[i]][v[i]]=b[v[i]][u[i]]=1;
	dfss(1,n,k,0,0);
	dfs(1,p,n);
	report(ans);
	vector<int> x(k,0);
	for(int i=1;i<=len;i++)
	{
		for(int j=0;j<k;j++) x[j]=f[i][j];
		invert(x);
	}
	return ;
}
