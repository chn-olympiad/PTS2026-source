#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
long long c,t,u,v,e[20][20],n,m,k,p,mxti,mxnum,vis[20];
vector<long long> how[30],fin[30];
void init(int cc, int tt)
{
	c=cc;
	t=tt;
	return;
}
void dfs2(long long w,long long con)
{
	if (w>k)
	{
		dfs1(con+1);
		return;
	}
	for (int i=1;i<=n;i++)
	{
		if (vis[i]==0)
		{
			vis[i]=1;
			how[con].push_back(i);
			dfs2(w+1,con);
			how[con].pop_back();
			vis[i]=0;
		}
	}
	return;
}
long long get(long long w)
{
	for (int i=1;i<w;i++)
	{
		for (int j=0;j<k;j++)
		{
			for (int l=j;l<k;l++)
			{
				e[how[i][j]][how[i][k]]^=1;
			}
		}
	}
	long long cnt=0;
	for (int i=1;i<=n;i++)
	{
		for (int j=i;j<=n;j++)
		{
			cnt+=e[i][j];
		}
	}
	return cnt;
}
void dfs(long long w)
{
	long long cnt=get(w);
	if (cnt>mxnum)
	{
		mxnum=cnt;
		for (int i=1;i<w;i++)
		{
			fin[i].clear();
			for (int j=0;j<k;j++)
			{
				fin[i].push_back(how[i][j]);
			}
		}
		return;
	}
	if (w>mxti) return;
	dfs2(1,w);
}
void starmap(int nn, int mm, int kk, int pp, std::vector<int> uu,std::vector<int> vv)
{
	n=nn;
	m=mm;
	k=kk;
	p=pp;
	long long lenu=uu.size(),lenv=vv.size();
	for (int i=0;i<=lenu;i++)
	{
		u=uu[i];
		v=vv[i];
		e[u][v]=e[v][u]=1;
	}
	mxti=n*(n-1)/2-lenu;
	mxti=min(mxti,p);
	mxnum=lenu;
	dfs(1);
	report(mxnum);
	return;
}
