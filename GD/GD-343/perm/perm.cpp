#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int c,t;
void init(int c,int t)
{return;}
int a[N];bool v[N];
vector<int>ans;
vector<int>perm(int n)
{
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	if(query(0,0))
	{
		memset(a,0,sizeof(a));
		memset(v,0,sizeof(v));
		a[n]=query(0,n-1-1);
		v[a[n]]=1;
		a[1]=0;
		v[a[1]]=1;
		for(int i=n-1;i>1;i--)
		{
			int x=query(0,i-1-1);
			if(v[x])continue;
			a[i]=x;v[a[i]]=1;
		}
		for(int i=1+1,j=0;i<=n-1&&j<=n;i++)
			if(!a[i])
			{
				for(;v[j]&&j<=n;j++);
				a[i]=j;v[j]=1;
			}
		ans.clear();
		for(int i=1;i<=n;i++)
			ans.push_back(a[i]);
		return ans;
	}
	else
	{
		memset(a,0,sizeof(a));
		memset(v,0,sizeof(v));
		a[n]=query(0,n-1-1);
		v[a[n]]=1;
		for(int i=n-1;i>1;i--)
		{
			int x=query(0,i-1-1);
			a[i]=x;v[a[i]]=1;
			if(!x)
			{
				for(int k=1,j=n-1;k<i&&j>=1;k++)
					if(!a[k])
					{
						for(;v[j]&&j;j--);
						a[k]=j;v[j]=1;
					}
				break;
			}
		}
		ans.clear();
		for(int i=1;i<=n;i++)
			ans.push_back(a[i]);
		return ans;
	}
}
/*
9 2
6
0 5 1 3 4 2
*/
