#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){}
bool e[505][505];
void inv(vector<int>s)
{
	invert(s);
	for(int x:s)for(int y:s)if(x!=y)e[x][y]^=1;
}
namespace Sub1
{
int n,k;
bool vis[25];
bool v1[155];
int sz=0;
bool ff;
bitset<155>xxj[155];
bitset<155>edge,now;
bitset<155>cz[155];
typedef vector<int>vi;
vi xj[155];
void ins(bitset<155>bs,vi v)
{
	bitset<155>ccz;
	for(int i=n*(n-1)/2-1;~i;i--)if(bs[i])
	{
		if(!v1[i])
		{
			v1[i]=1;
			xxj[i]=bs;
			xj[i]=v;
			ccz[i]=1;
			cz[i]=ccz;
			sz++;
			return;
		}
		bs^=xxj[i];
		ccz^=cz[i];
	}
}
void dfs(int x,int p)
{
	if(k-x+1>n-p+1)return;
	if(x==k+1)
	{
		bitset<155>bs;
		int cnt=0;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)
		{
			if(vis[i]&&vis[j])bs[cnt]=1;
			cnt++;
		}
		vi vec;
		for(int i=1;i<=n;i++)if(vis[i])vec.push_back(i);
		ins(bs,vec);
		return;
	}
	for(int i=p;i<=n;i++)
	{
		vis[i]=1;
		dfs(x+1,i+1);
		vis[i]=0;
	}
}
void dfs2(int x,int p)
{
	if(x==k+1)
	{
		bitset<155>bs=edge^now;
		bitset<155>ccz;
		bool fl=1;
		for(int i=n*(n-1)/2-1;~i;i--)if(bs[i])
		{
			if(v1[i])bs^=xxj[i],ccz^=cz[i];
			else
			{
				fl=0;
				break;
			}
		}
		if(fl)
		{
			report(n*(n-1)/2-k);
			for(int i=0;i<n*(n-1)/2;i++)if(ccz[i])invert(xj[i]);
			ff=1;
		}
		return;
	}
	for(int i=p;i<n*(n-1)/2;i++)
	{
		now[i]=1;
		dfs2(x+1,i+1);
		if(ff)return;
		now[i]=0;
	}
}
void solve(int nn,int kk)
{
	memset(v1,0,sizeof(v1));
	memset(xxj,0,sizeof(xxj));
	sz=0;
	ff=0;
	memset(cz,0,sizeof(cz));
	edge.reset(),now.reset();
	n=nn,k=kk;
	for(int i=0;i<n*(n-1)/2;i++)xj[i].clear();
	dfs(1,1);
	int cnt=0;
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)
	{
		if(!e[i][j])edge[cnt]=1;
		cnt++;
	}
	for(int i=0;i<=n*(n-1)/2;i++)
	{
		k=i;
		dfs2(1,0);
		if(ff)break;
	}
}
}
void starmap(int n,int m,int k,int p,vector<int>U,vector<int>V)
{
	memset(e,0,sizeof(e));
	for(int i=0;i<m;i++)e[U[i]][V[i]]=e[V[i]][U[i]]=1;
	if(k==3)
	{
		int ans=n*(n-1);
		for(int i=1;i<=n;i++)
		{
			int s=0;
			for(int j=1;j<=n;j++)s^=e[i][j];
			if(s!=((n-1)&1)&&(k&1))ans--;
		}
		report(ans/2);
		for(int i=1;i<=n;i++)
		{
			int lst=0;
			for(int j=1;j<=n;j++)if(!e[i][j]&&i!=j)
			{
				if(!lst)lst=j;
				else
				{
					vector<int>v={i,j,lst};
					inv(v);
					lst=0;
				}
			}
		}
		return;
	}
	if(n<=18)
	{
		Sub1::solve(n,k);
		return;
	}
	/*
	if(n<=18)
	{
		Sub1::solve(n,k);
		return;
	}
	*/
	int ans=n*(n-1);
	for(int i=1;i<=n;i++)
	{
		int s=0;
		for(int j=1;j<=n;j++)s^=e[i][j];
		if(s!=((n-1)&1)&&(k&1))ans--;
	}
	report(ans/2);
}
