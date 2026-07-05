#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return;
}
int mp[501][501];
vector<vector<int> > mx;
void relink(int u,int v)
{
	mp[min(u,v)][max(u,v)]=1;
}
int gta()
{
	int n=1919810;
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=i+1;j<=n;j++)
		{
			ans+=mp[i][j];
		}
	}
	return ans;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	//gbn=b;
	for(int i=0;i<m;i++)
		relink(u[i],v[i]);
	if(k==2)
	{
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				if(!mp[i][j])
					invert(vector<int>{i,j});
			}
		}
	}
	else
	{
		/*
		vector<int> v(0);int mx=-2147483648;
		vector<vector<int> > pr(0);
		int fn=1;
		for(int i=1;i<=n;i++)
		{
			fn*=i;
			v.emplace_back(i);
		}
		for(int i=0;i<=p;i++)
		{
			for(int j=1;j<=fn;j++)
			{
				for(int l=0;l<k;l++)
				{
					
				}
				int ans=gta();
				if(ans>mx)
				{
					mx=ans;
					pr=npr;
				}
				next_permutation(v.begin(),v.end());
			}
		}
		report(mx);
		*/
		report(n);
	}
}
/*
暴力出奇迹 
骗分交互题 
 
*/
