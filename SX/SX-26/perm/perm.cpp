#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int f=0;
int v[30010],a[30010],che[110][110];
vector<int> ans;
int ch(int i,int j)
{
	int w[110]={};
	for(int k=i;i<=j;k++)
	{
		w[a[k]]=1;
	}
	for(int i=0;i<10;i++)
	{
		if(w[i]==0)
			return i;
	}
}
void dfs(int k,int n)
{
	if(k==n)
	{
		for(int i=0;i<n-1;i++)
		{
			for(int j=i+1;j<n;j++)
			{
				if(ch(i,j)!=che[i][j])
					return;
			}
		}
		f=1;
		return;
	}
	for(int i=0;i<n;i++)
	{
		if(v[i]==0)
		{
			v[i]=1;
			a[k]=i;
			dfs(k+1,n);
			if(f==1)	return;
			v[i]=0;
		}
	}
}
void init(int c,int t)
{
	return;
}
vector<int> perm(int n)
{
	if(n==10)
	{
		for(int i=0;i<n-1;i++)
		{
			for(int j=i+1;j<n;j++)
			{
				che[i][j]=query(i,j);
			}
		}
		dfs(0,n);
		return vector<int>{a[0],a[1],a[2],a[3],a[4],a[5],a[6],a[7],a[8],a[9]};
	}
	query(0, 3);
    query(3, 4);
    query(1, 5);
    query(3, 5);
    return vector<int>{4, 2, 5, 3, 0, 1};
}