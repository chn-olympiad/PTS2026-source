#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int cc,ct,ln,lk,lm;
int mp[505][505];
void init(int c,int t)
{
	cc=c,ct=t;
}
vector<int>vis;
int mx=-1;
vector<int>best;
vector<vector<int>>anss;
void dfs(int x,int l)
{
	if(l>lk)
	{
		int tmp=0;
		for(auto i:vis)
		{
			for(auto j:vis)
			{
				tmp+=mp[i][j];
			}
		}
		tmp>>=1;
		int al=(lk*(lk-1))>>1;
		if(al-tmp>tmp)
		{
			if(al-tmp-tmp>mx)
			{
				mx=al-tmp-tmp;
				best=vis;
			}
		}
		return;
	}
	for(int i=x+1;i<=ln;i++)
	{
		vis.push_back(i);
		dfs(i,l+1);
		vis.pop_back();
	}
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	memset(mp,0,sizeof mp);
	anss.clear();
	vis.clear();
	ln=n;
	lk=k;
	lm=m;
	for(int i=0;i<m;i++)
	{
		mp[u[i]][v[i]]=1;
		mp[v[i]][u[i]]=1;
	}
	do
	{
		best.clear();
		mx=-1;
		dfs(0,1);
		if(mx!=-1)
		{
			for(auto i:best)
			{
				for(auto j:best)
				{
					if(i==j)continue;
					mp[i][j]^=1;
				}
			}
			anss.push_back(best);
			p--;
			lm+=mx;
		}
	}while(mx!=-1&&p);
	report(lm);
	for(auto i:anss)
	{
		invert(i);
	}
}
