#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int mc,mt,mn,a[30005],vis[30005],f,dis[15][15],flag[15];
vector<int> ans;
void init(int cc, int tt)
{
	mc=cc;
	mt=tt;
	return;
}
bool check()
{
	for (int i=0;i<mn;i++)
	{
		int pos=0;
		memset(flag,0,sizeof(flag));
		for (int j=i;j<mn;j++)
		{
			flag[a[j]]=1;
			while(flag[pos]) pos++;
			if (pos!=dis[i][j]) return 0;
		}
	}
	return 1;
}
void dfs(int w)
{
	if (f==1)
	{
		return;
	}
	if (w==mn)
	{
		if (check())
		{
			f=1;
			for (int i=0;i<mn;i++)
			{
				ans.push_back(a[i]);
			}
		}
		return;
	}
	for (int i=0;i<mn;i++)
	{
		if (!vis[i])
		{
			vis[i]=1;
			a[w]=i;
			dfs(w+1);
			vis[i]=0;
		}
	}
	return;
}
std::vector<int> perm(int nn)
{
	mn=nn;
	if (mc>=1&&mc<=3)
	{
		ans.clear();
		f=0;
		memset(vis,0,sizeof(vis));
		memset(a,0,sizeof(a));
		for (int i=0;i<mn;i++)
		{
			for (int j=i;j<mn;j++)
			{
				dis[i][j]=query(i,j);
			}
		}
		dfs(0);
		return ans;
	}
	return ans;
}
