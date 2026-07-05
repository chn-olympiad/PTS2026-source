#include<bits/stdc++.h>
#include "starmap.h"
#define N 50
using namespace std;
int tot,ans,lim,sum;
bool a[N][N];
vector<int>v[100005],res;
void init(int c, int t)
{
  return;
}
void dfs1(int len,int lim,int n,int last,vector<int>op)
{
	if(len==lim)
	{
		v[++tot]=op;
		return;
	}
	for(int i=last+1;i<=n;i++)
	{
		op.push_back(i);
		dfs1(len+1,lim,n,i,op);
		op.pop_back();
	}
	return;
}
void dfs2(int k,int n,int last,vector<int>op)
{
	if(ans==n*(n-1)/2) return;
	// cerr<<k<<endl;
	if(sum>ans)
	{
		ans=sum,res=op;
		// cerr<<"[d] "<<sum<<endl;
		// for(int now:res) cerr<<now<<" ";
		// cerr<<endl;
	}
	if(ans==n*(n-1)/2) return;
	if(k>lim) return;
	for(int i=last+1;i<=tot;i++)
	{
		for(int x=0;x<v[i].size();x++)
		{
			for(int y=x+1;y<v[i].size();y++)
			{
				if(a[v[i][x]][v[i][y]]==1) sum--;
				else sum++;
				a[v[i][x]][v[i][y]]^=1;
			}
		}
		op.push_back(i);
		dfs2(k+1,n,i,op);
		op.pop_back();
		for(int x=0;x<v[i].size();x++)
		{
			for(int y=x+1;y<v[i].size();y++)
			{
				if(a[v[i][x]][v[i][y]]==1) sum--;
				else sum++;
				a[v[i][x]][v[i][y]]^=1;
			}
		}
	}
	return;
}
void starmap(int n, int m, int k, int p, vector<int> ylc,vector<int> cx)
{
	tot=ans=0;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=0;
	for(int i=0;i<m;i++) a[ylc[i]][cx[i]]=1;
	if(k==2)
	{
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++) for(int j=i+1;j<=m;j++) if(!a[i][j]) invert({i,j});
		return;
	}
	if(k==4) lim=5;
	else lim=8;
	sum=m;
	dfs1(0,k,n,0,{});
	dfs2(1,n,0,{});
	// cerr<<endl;
	// for(int i=1;i<=tot;i++)
	// {
	// 	for(int j:v[i]) cerr<<j<<" ";
	// 	cerr<<endl;
	// }
	// cerr<<ans<<endl;
	// for(int now:res) cerr<<"[c] "<<now<<endl;
	report(ans);
	for(int now:res) invert(v[now]);
	return;
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

./starmap

*/