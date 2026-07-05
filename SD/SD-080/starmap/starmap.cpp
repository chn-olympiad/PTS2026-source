#include "starmap.h"
//#include<bits/stdc++.h>
//using namespace std;
int cc,tt,nn,pp;
void init(int c, int t) {
	cc=c,tt=t;
    return;
}
bool bj[20][20];
int tong[20],kk;
vector< vector<int> > a;
void dfs1(int x)
{
	if(x==kk+1)
	{
		vector<int> yu;
		for(int i=1;i<=kk;i++) yu.push_back(tong[i]);
		a.push_back(yu);
		return ;
	}
	for(int i=tong[x-1]+1;i<=nn;i++)
	{
		tong[x]=i;
		dfs1(x+1); 
	}
}
bool bjj[100005],l[20][20];
int max1=-1;
vector<int> ans;
void dfs(int x,int y)
{
	if(y>pp) return ;
	if(x==a.size())
	{
		for(int i=1;i<=nn;i++)
			for(int j=1;j<=nn;j++) l[i][j]=bj[i][j];
		for(int i=0;i<a.size();i++)
		{
			if(bjj[i])
			{
				for(int j=0;j<a[i].size();j++)
				{
					for(int p=j+1;p<a[i].size();p++)
						l[a[i][j]][a[i][p]]^=1,l[a[i][p]][a[i][j]]^=1;
				}
			}
		}
		int cnt=0;
		for(int i=1;i<=nn;i++)
			for(int j=i+1;j<=nn;j++) cnt+=l[i][j];
		if(cnt>max1)
		{
			max1=cnt;
			ans.clear();
			for(int i=0;i<a.size();i++)
				if(bjj[i]) ans.push_back(i);
		}
		return ;
	}
	bjj[x]=0;
	dfs(x+1,y);
	bjj[x]=1;
	dfs(x+1,y+1);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    	nn=n,kk=k,pp=p;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++) bj[i][j]=0;
	for(int i=0;i<m;i++)
	{
		bj[u[i]][v[i]]=bj[v[i]][u[i]]=1;
		max1++;
	}
	a.clear();
	max1=-1,ans.clear();
	dfs1(1);
	dfs(0,0);
	report(max1);
	if(max1<=p)
	for(int i=0;i<ans.size();i++)
	{
		invert(a[ans[i]]);
	}
   // invert(std::vector<int>{1, 3});
  //  invert(std::vector<int>{1, 4});
  //  invert(std::vector<int>{2, 4});
  //  invert(std::vector<int>{3, 4});
}
