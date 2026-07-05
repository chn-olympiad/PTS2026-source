#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t)
{
	return ;
}
int c[505][505];
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	memset(c,0,sizeof(c));
	for(ll i=1;i<=n;i++) c[i][i]=1;
	for(ll i=0;i<m;i++)
	{
		c[u[i]][v[i]]=c[v[i]][u[i]]=1;
	}
	report(n*(n-1)/2);
	for(ll i=1;i<=n;i++)
	{
		for(ll j=i+1;j<=n;j++)
		{
			if(!c[i][j]) invert(vector<int>{i,j});
		}
	}
}