#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int mp[515][515],ka,na,ma,js,qa;
vector<int>a[1000005];
void init(int c, int t)
{
    return;
}
void xq(int u,int x)
{
	if(x==ka)
	{
		int tot=0;
		for(int i=0;i<x-1;++i)
		{
			for(int j=1+i;j<x;++j)
			{
				if(mp[a[js][i]][a[js][j]])
				{
					--tot;
				}
				else
				{
					++tot;
				}
			}
		}
		if(tot>0)
		{
			++js;
			a[js]=a[js-1];
			for(int i=0;i<x-1;++i)
			{
				for(int j=1+i;j<x;++j)
				{
					mp[a[js][i]][a[js][j]]^=1;
				}
			}
			ma+=tot;
		}
		return;
	}
	for(int i=u+1;i<=na-ka+x+1;++i)
	{
		a[js].push_back(i);
		xq(i,x+1);
		a[js].pop_back();
	}
	return;
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v)
{
	a[1].clear();
	na=n;
	ka=k;
	js=1;
	ma=m;
	qa=p;
	for(int i=1;i<n;++i)
	{
		for(int j=i+1;j<=n;++j)
		{
			mp[i][j]=0;
		}
	}
	for(int i=0;i<m;++i)
	{
		mp[u[i]][v[i]]=1;
	}
	do
	{
		m=ma;
		for(int i=1;i<=n-k+1;++i)
		{
			a[js].push_back(i);
			xq(i,1);
			a[js].pop_back();
		}
	}while(m<ma);
	report(ma);
	for(int i=js-1;i;--i)
	{
		invert(a[i]);
	}
	return;
}