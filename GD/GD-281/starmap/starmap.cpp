#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int w[505][505],N,K,cnt,cs,an,xl[505];
map<int,int> pp;
void init(int c,int t)
{
    return;
}
void hi(int x);
void zy(int x,int y,int z)
{
	if(x>K)
	{
		for(int i=1;i<=K;i++)
		{
			for(int j=i+1;j<=K;j++)
			{
				z^=(1<<w[xl[i]][xl[j]]);
			}
		}
		if(!pp[z])pp[z]=1,hi(z);
		return;
	}
	if(y>N)return ;
	zy(x,y+1,z);
	xl[x]=y;
	zy(x+1,y+1,z);
}
void hi(int x)
{
//	cout<<x<<'\n';
	int zs=0;
	for(int i=1;i<=N;i++)
	{
		for(int j=i+1;j<=N;j++)
		{
			if(x&(1<<w[i][j]))zs++;
		}
	}
	an=max(an,zs);
	zy(1,1,x);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	if(k==2)
	{
		report(n*(n-1)/2);
		return ;
	}
	N=n;
	K=k;
	pp.clear();
	cnt=cs=an=0;
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)w[i][j]=cnt++;
	for(int i=0;i<m;i++)cs|=(1<<w[u[i]][v[i]]);
	pp[cs]=1;
	hi(cs);
    report(an);
}
