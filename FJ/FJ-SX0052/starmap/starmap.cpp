#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int deg[501],es[501][501],re;
vector<int>op;

void init(int c, int t)
{
	
}

void change(int p,int n)
{
	int x=0,y=0;
	for(int i=1;i<=n;i++)
	{
		if(!es[p][i]&&p!=i)
		{
			if(!x)x=i;
			else if(!y)
			{
				y=i;
				break;
			}
		}
	}
	deg[p]+=2;deg[x]++;deg[y]++;
	es[p][x]=es[p][y]=es[x][p]=es[y][p]=1;
	if(es[x][y])deg[x]--,deg[y]--;
	else deg[x]++,deg[y]++;
	es[x][y]^=1;es[y][x]^=1;
	op.clear();
	op.push_back(p);op.push_back(x);op.push_back(y);
	invert(op);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v)
{
	re=0;
	for(int i=1;i<=n;i++)
	{
		deg[i]=0;
		for(int j=1;j<=n;j++)
		{
			es[i][j]=0;
		}
	}
	for(int i=0;i<m;i++)
	{
		deg[u[i]]++;
		deg[v[i]]++;
		es[u[i]][v[i]]=es[v[i]][u[i]]=1;
	}
	for(int i=1;i<=n;i++)
	{
		re+=(n-1-deg[i])%2;
	}
	if(k%2)
	{
		int x=n*(n-1)/2-re/2;
		if(k%4==1&&x%2!=m%2)x--;
		report(x);
	}
	else if(k%4==0&&n*(n-1)/2%2!=m%2)report(n*(n-1)/2-1);
	else report(n*(n-1)/2);
	if(k==2)
	{
		for(int i=0;i<m;i++)
		{
			op.clear();
			op.push_back(u[i]);
			op.push_back(v[i]);
			invert(op);
		}
		return;
	}
	if(k==3)
	{
		for(int i=1;i<=n;i++)
		{
			for(;n-1-deg[i]>1;)
			{
				change(i,n);
			}
		}
		return;
	}
}
