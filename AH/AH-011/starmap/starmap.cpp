#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int C;
void init(int c,int t)
{
	return;
}
bool in[3012][3012];
int dd[3012];
void flip(int x,int y)
{
	if(in[x][y]) dd[x]--;
	if(!in[x][y]) dd[x]++;
	in[x][y]=!in[x][y];
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	memset(in,0,sizeof in);
	memset(dd,0,sizeof dd);
	for(int i=0;i<=m-1;i++)
	{
		in[u[i]-1][v[i]-1]=true;
		in[v[i]-1][u[i]-1]=true;
	}
	int ans=n*(n-1);
	for(int i=0;i<=n-1;i++)
	{
		int d=0;
		for(int j=0;j<=n-1;j++)
			if(in[i][j]) d++;
		if((d&1)!=((n-1)&1)) ans--;
		dd[i]=d;
	}
	report(ans/2);
	int f=ans/2-m;
	while(f--)
	{
		int p0=0,p1=0,p2=0;
		while(dd[p0]>=n-2&&p0<n) p0++;
		if(p0==n) break;
		while(p1==p0||in[p1][p0])
		{
			p1++;
			p2++;
		}
		p2++;
		while(p2==p0||in[p2][p0]) p2++;
		vector<int> v;
		v.push_back(p0+1);
		v.push_back(p1+1);
		v.push_back(p2+1);
		invert(v);
		flip(p0,p1);
		flip(p1,p2);
		flip(p2,p0);
		flip(p0,p2);
		flip(p2,p1);
		flip(p1,p0);
	}
}
// 10:10 - 11:10, 12 points

