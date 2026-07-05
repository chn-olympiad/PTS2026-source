#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

int id,T;

void init(int c, int t) {
	id=c;
	T=t;
    return;
}

int nn,kk;
bool st[502][502];
bool tem[502][502];
vector<int> lis[505];
int ans;
vector<int> anss[505];

int solve(int step)
{
	for (int i=1;i<=nn;i++)
	{
		for (int j=i+1;j<=nn;j++)
		{
			tem[i][j]=st[i][j];
		}
	}
	for (int z=1;z<=step;z++)
	{
		for (int i=0;i<kk;i++)
		{
			for (int j=i+1;j<kk;j++)
			{
				int x=lis[z][i];
				int y=lis[z][j];
				if (x>y) swap(x,y);
				tem[x][y]=!tem[x][y];
			}
		}
	}
	int cnt=0;
	for (int i=1;i<=nn;i++)
	{
		for (int j=i+1;j<=nn;j++)
		{
			if (tem[i][j]) cnt++;
		}
	}
	return cnt;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	memset(st,0,sizeof(st));
	memset(tem,0,sizeof(tem));
	
	srand(time(NULL));
	nn=n;
	kk=k;
	ans=0;
	for (int i=0;i<m;i++)
	{
		if (u[i]>v[i]) swap(u[i],v[i]);
		st[u[i]][v[i]]=1;
	}
	int te[502]={};
	for (int i=1;i<=k;i++) te[i]=1;
	for (int z=1;z<=20000;z++)
	{
		int step=rand()%min(500,p+1);
		for (int i=1;i<=step;i++)
		{
			lis[i].clear();
			srand(time(NULL));
			random_shuffle(te+1,te+n+1);
			for (int j=1;j<=n;j++)
			{
				if (te[j]) lis[i].push_back(j);
			}
		}
		int num=solve(step);
		if (ans<num)
		{
			ans=num;
			for (int i=1;i<=step;i++)
			{
				anss[i].clear();
				anss[i]=lis[i];
			}
			anss[step+1].clear();
		}
	}
	report(ans);
	for (int i=1;anss[i].size();i++)
	{
		invert(anss[i]);
	}
}
