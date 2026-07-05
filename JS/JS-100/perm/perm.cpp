#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[11],vis[30001],mp[11][11];
int q[30001];
vector<int>v;
void init(int c, int t)
{
	return;
}
int mex(int l,int r,int n)
{
	for(int i=0;i<=n+1;i++)
	{
		if(vis[i]!=l)
		{
			return i;
		}
	}
	return n+1;
}
bool check(int n)
{
	for(int l=0;l<n;l++)
	{
		for(int r=l;r<n;r++)
		{
			vis[r]=l;
			if(mex(l,r,n)!=mp[l][r])
			{
				return false;
			}
		}
	}
	return true;
}
std::vector<int> perm(int n)
{
	v.clear();
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	if(n<=10)
	{
		memset(vis,-1,sizeof vis);
		for(int l=0;l<n;l++)
		{
			for(int r=l;r<n;r++)
			{
				mp[l][r]=query(l,r);
			}
		}
		for(int i=0;i<n;i++)
		{
			a[i]=i;
		}
		
		do
		{
			if(check(n))
			{
				for(int i=0;i<n;i++)
				{
					v.push_back(a[i]);
				}
				break;
			}
		}while(next_permutation(a,a+n));
		return v;
	}
	for(int i=0;i<n;i++)
	{
		q[i]=query(0,i);
	}
	memset(vis,0,sizeof vis);
	for(int i=0;i<n;i++)
	{
		v.push_back(0);
	}
	if(q[0]==1)
	{
		int alreadyFull=0,lastEmpty=1;
		for(int i=1;i<n;i++)
		{
			if(q[i]!=q[i-1])
			{
				//int k=q[i]-q[i-1];
				int pos=i;
				while(alreadyFull<q[i]-1)
				{
					if(!vis[pos])
					{
						vis[pos]=1;
						v[pos]=++alreadyFull;
						pos--;
					}
					else
					{
						v[lastEmpty]=++alreadyFull;
						lastEmpty--;
						while(vis[lastEmpty])
						{
							lastEmpty++;
						}
					}
				}
			}
		}
		return v;
	}
	for(int i=n-2;i>=0;i--)
	{
		int k=q[i];
		if(!vis[k])
		{
			vis[k]=1;
			a[i+1]=k;
			continue;
		}
		
	}
	return v;
}
