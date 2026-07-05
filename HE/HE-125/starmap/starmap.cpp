#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int a[N],b[N],maxx;
bool flag[N][N];
void init(int c,int t)
{
	return;
}
void check(int k)
{
	int cnt=0;
	for(int i=1;i<=k;i++)
		for(int j=i+1;j<=k;j++)
		{
			if(flag[a[i]][a[j]])
				cnt--;
			else
				cnt++; 
		}
	if(cnt>maxx)
	{
		for(int i=1;i<=k;i++)
			b[i]=a[i];
		maxx=cnt;
	}
}
void dfs(int lst,int t,int k,int n)
{
	if(k-t+1>n-lst)
		return;
	if(t>k)
	{
		check(k);
		return;
	}
	if(lst==n)
		return;
	for(int i=lst+1;i<=n;i++)
	{
		a[t]=i;
		dfs(i,t+1,k,n);
	}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			flag[i][j]=false; 
	for(int i=0;i<m;i++)
		flag[u[i]][v[i]]=true;
	vector<int> vt[N];
	for(int i=1;i<=p;i++)
		vt[i].clear();
	int ans=m,cnt=0;
	while(cnt<p)
	{
		maxx=0;
		dfs(0,1,k,n);
		if(maxx==0)
			break;
		ans+=maxx;
		cnt++;
		for(int i=1;i<=k;i++)
			vt[cnt].push_back(b[i]);
		for(int i=1;i<=k;i++)
			for(int j=i+1;j<=k;j++)
				flag[b[i]][b[j]]^=1;
	}
	report(ans);
	for(int i=1;i<=cnt;i++)
		invert(vt[i]);
}
