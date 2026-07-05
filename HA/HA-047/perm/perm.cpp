#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll a[100][100],c[100];
bool b[100];
std::vector <int> e;
void dfs(ll now,ll n)
{
	if(now==n)
	{
		ll o[100];
		for(ll i=1;i<=n;i++)
		{
			for(ll j=i;j<=n;j++)
			{
				for(ll k=i;k<=j;k++)
				{
					o[c[k]]++;
				}
				for(ll k=0;k<=10;k++)
				{
					if(!o[k])
					{
						if(k!=a[i][j])
						{
							return ;
						}
						break;
					}
					o[k]=0;
				}				
			}
		}
		for(ll i=1;i<=n;i++)
		{
			e.push_back(c[i]);
		}
		return ;
	}
	for(ll i=0;i<=n-1&&!e.size();i++)
	{
		if(b[i])continue;
		c[now+1]=i,b[i]=1;
		dfs(now+1,n);
		b[i]=0;
	}
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	e.clear();
    for(ll i=1;i<=n;i++)
    {
    	for(ll j=i;j<=n;j++)
    	{
    		a[i][j]=query(i,j);
		}
	}
    return e;
}
