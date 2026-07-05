#include "starmap.h"
#include<iostream>
#include<vector>
#include<bitset>
using namespace std;
#define N 510
int mm,kk;
bool e[N][N];
void init(int c,int t)
{
	
}
pair<int,int> calc(vector<int> d)
{
	int ans0=0,ans1=0;
	for(int i=0;i<d.size();i++)
	for(int j=i+1;j<d.size();j++)
	if(e[d[i]][d[j]])
	 ans1++;
	else
	 ans0++;
	return make_pair(ans0,ans1);
}
void opt(vector<int> d)
{
	for(int i=0;i<d.size();i++)
	for(int j=i+1;j<d.size();j++)
	{
		if(e[d[i]][d[j]])
		{
			e[d[i]][d[j]]=false;
			e[d[j]][d[i]]=false;
		}
		else
		{
			e[d[i]][d[j]]=true;
			e[d[j]][d[i]]=true;
		}
	}
}
/*
void dfs(int u)
{
	vis[u]=true;
	ok[u][u]=true;
	for(int i=0;i<=kk-1;i++)
	{
		int j=(kk-1)-i;
		if(u>=i&&mm-u>=j)
		{
			if(!vis[u-i+j])
			{
				dfs(u-i+j);
				for(int t=0;t<=mm;t++)
				if(ok[u-i+j][t])
				 ok[u][t]=1;
			}
		}
	}
}
*/
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	for(int i=1;i<=n;i++)
	for(int j=1;j<=n;j++)
	 e[i][j]=false;
	for(int i=0;i<m;i++)
	{
		e[u[i]][v[i]]=e[v[i]][u[i]]=true;
	}
	/*
	if(k!=3)
	{
		kk=k;
		mm=n-1;
		for(int t=1;t<=mm;t++)
		{
//			cerr<<"now T="<<t<<endl;
			for(int i=0;i<=mm;i++)
			{
				vis[i]=false;
				for(int j=0;j<=mm;j++)
				{
					ok[i][j]=false;
				}
			}
			dfs(t);
			for(int j=0;j<=mm;j++)
			 okk[t][j]=ok[t][j];
		}
		int sum=0;
		for(int i=1;i<=n;i++)
		{
			int cnt=0;
			for(int j=1;j<=n;j++)
			if(j!=i)
			{
				if(!e[i][j])
				 cnt++;
			}
			for(int j=0;j<=n-1;j++)
			if(okk[cnt][j])
			{
//				cerr<<cnt<<"-->"<<j<<endl;
				sum+=j;
				break;
			}
		}
		if(sum&1)
		 sum++;
		report(n*(n-1)/2-sum/2);
		return;
	}
	*/
	vector<vector<int> > ans;
	for(int i=1;i<=n;i++)
	{
		vector<int> d;
		for(int j=1;j<i;j++)
		if(!e[i][j])
		 d.push_back(j);
		while(d.size()>=k-1)
		{
			vector<int> b;
			b.push_back(i);
			for(int t=1;t<=k-1;t++)
			{
				b.push_back(d.back());
				d.pop_back();
			}
			opt(b);
			ans.push_back(b);
		}
		d.clear();
		for(int j=i+1;j<=n;j++)
		if(!e[i][j])
		 d.push_back(j);
		while(d.size()>=k-1)
		{
			vector<int> b;
			b.push_back(i);
			for(int t=1;t<=k-1;t++)
			{
				b.push_back(d.back());
				d.pop_back();
			}
			opt(b);
			ans.push_back(b);
		}
		if(d.size()==1)
		{
			for(int j=1;j<i;j++)
			if(!e[i][j])
			{
				d.push_back(i);
				d.push_back(j);
				opt(d);
				ans.push_back(d);
				break;
			}
		}
	}
	vector<int> tmp;
	for(int i=1;i<=n;i++)
	 tmp.push_back(i);
	pair<int,int> res=calc(tmp);
	report(res.second);
	if(ans.size()>p)
	 return;
	for(vector<int> w:ans)
	{
		invert(w);
	}
}
