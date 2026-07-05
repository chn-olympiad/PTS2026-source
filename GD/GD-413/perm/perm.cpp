#include<cstdio>
#include<vector>
#include<perm.h>
using namespace std;
const int maxn=105;
int c,t;
void init(int x,int y)
{
	c=x;t=y;
}
int a[maxn][maxn],vis[maxn],n;
int flag;
vector<int> v;
int m[maxn];
int check(int l,int r)
{
	for(int i=1;i<=n;i++)m[i]=0;
	for(int i=l;i<=r;i++)
		m[v[i]]=1;
	for(int i=1;i<=n;i++)
		if(!m[i])return i;
}
inline void dfs(int x)
{
	if(x==n)
	{
		for(int i=0;i<n;i++)
			for(int j=0;j<n;j++)
				if(i!=0||j!=n-1)
					if(check(i,j)!=a[i][j])
						return;
		flag=1;
		return;
	}
	for(int i=1;i<=n;i++)
		if(!vis[i])
		{
			vis[i]=1;
			v[x]=i;
			dfs(x+1);
			if(flag)return;
			vis[i]=0;
		}
}
vector<int> perm(int x)
{
	n=x;
	v.clear();
	for(int i=0;i<n;i++)
	{
		v.push_back(0);
		for(int j=i;j<n;j++)
			a[i][j]=0;
	}
	for(int i=0;i<n;i++)
		for(int j=i;j<n;j++)
			if(i!=0||j!=n-1)a[i][j]=query(i,j);
	dfs(0);
	return v;
}
/*
grader.cpp -o perm -std=gnu++14 -O2 -static*/ 
