#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#include "starmap.h"

using namespace std;

const int N=510;

int C,T,n,m,k,p;
int g[N][N],deg[N],ans;
bool st[N];
vector<vector<int>> res;

void init(int c, int t)
{
	C=c,T=t;
    return;
}

void dfs(int x,vector<int> lst)
{
	if(p==0)return;
	if(x==0)
	{
		for(int i=0;i<n;i++)
		{
			lst.push_back(i);
			dfs(x+1);
		}
		return;
	}
	else if(x==k-1)
	{
		int cnt=0;
		for(int i=0;i<k;i++)
		{
			for(int j=0;j<k;j++)
			{
				if(i==j)continue;
				if(g[lst[i]][lst[j]])cnt--;
				else cnt++;
			}
		}
		if(cnt>0)
		{
			p--;
			res.push_back(lst);
			for(int i=0;i<k;i++)
			{
				for(int j=0;j<k;j++)
				{
					if(i==j)continue;
					if(g[lst[i]][lst[j]])g[lst[i]][lst[j]]=0;
					else g[lst[i]][lst[j]]=1;
				}
			}
			ans+=cnt;
		}
		return;
	}
	else
	{
		for(int i=lst[x-1];i<n;i++)
		{
			lst.push_back(i);
			dfs(x+1);
		}
		return;
	}
	return;
}

void starmap(int nn,int mm,int kk,int pp,vector<int> u,vector<int> v)
{
	res.clear();
	ans=0;
	n=nn,m=mm,k=kk,p=pp;
	ans=m;
	for(int i=0;i<n;i++)for(int j=0;j<n;j++)g[i][j]=0;
	for(int i=0;i<n;i++)deg[i]=0;
	for(int i=0;i<m;i++)
	{
		deg[u[i]]++;
		deg[v[i]]++;
		g[u[i]][v[i]]=g[v[i]][u[i]]=1;

	}
	if(C>=5&&C<=7)
	{
		for(int i=0;i<n;i++)
		{
			if(deg[i]<=n-3)
			{
				int p1=-1,p2=-1;
				for(int j=0;j<n;j++)
				{
					if(g[i][j]==0)
					{
						if(p1==-1)p1=j;
						else if(p2==-1)
						{
							p2=j;
							continue;
						}
					}
				}
				g[i][p1]=g[p1][i]=1;
				g[i][p2]=g[p2][i]=1;
				g[p1][p2]=g[p2][p1]=!g[p1][p2];
				deg[i]+=2;
				deg[p1]+=1+(g[p1][p2]?1:-1);
				deg[p2]+=1+(g[p1][p2]?1:-1);
				ans+=2+(g[p1][p2]?1:-1);
				vector<int> v;
				v.push_back(i);
				v.push_back(p1);
				v.push_back(p2);
			}
		}
		report(ans);
		for(auto i:res)invert(i);
		return;
	}
	while(p)
	{		
		vector<int> lst;
		dfs(0,lst);
	}
	report(ans);
	for(auto i:res)invert(i);
}
