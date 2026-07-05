#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void report(int c);
void invert(vector<int> s);
int g[510][510];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	memset(g,0,sizeof(g));
	vector<int> s[200010];
	int cnt=0,i,j,l;
	for(i=0;i<m;i++)
		g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	while(1)
	{
		int f=1;
		for(i=1;i<n;i++)
		{
			for(j=i+1;j<=n;j++)
			{
				for(l=1;l<=n;l++)
				{
					if(l==i||l==j)
						continue;
					if(!g[i][l]&&!g[j][l])
					{
						g[i][l]=g[j][l]=g[l][i]=g[l][j]=1;
						g[i][j]^=1;
						s[++cnt].push_back(i);
						s[cnt].push_back(j);
						s[cnt].push_back(l);
						f=0;
					}
				}
			}
		}
		if(f)
			break;
	}
	int ans=0;
	for(i=1;i<=n;i++)
	{
		for(j=i+1;j<=n;j++)
			ans+=g[i][j];
	}
	report(ans);
	for(i=1;i<=cnt;i++)
		invert(s[i]);
}
void init(int c, int t)
{
	
}
