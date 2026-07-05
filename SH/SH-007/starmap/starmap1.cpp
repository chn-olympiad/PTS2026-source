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
	int ans=n*(n-1);
	for(int i=1;i<=n;i++)
	{
		int s=0;
		for(int j=1;j<=n;j++)s^=e[i][j];
		if(s!=((n-1)&1)&&(k&1))ans--;
	}
	report(ans/2);
}
