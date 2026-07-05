#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
map<pair<int,int>,int> mp;
bool flag;
void init(int id,int T){flag=(id>=9&&id<=10);}
int qry(int l,int r)
{
	if(mp.count({l,r}))return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
}
vector<int> perm(int n)
{
	mp.clear();
	vector<int> ans(n),a(n);
	int l=-1,r=n-1,mid;
	if(flag)l=r=0;
	else
	{
		while(l+1<r)
		{
			mid=l+r>>1;
			if(qry(0,mid))r=mid;
			else l=mid;
		}
	}
	ans[r]=0,l=r;
	int k=0;
	for(int i=1; i<n; i++)
	{
		if(query(0,r)>i)
		{
			int L=-1,R=l,mid;
			while(L+1<R)
			{
				mid=L+R>>1;
				if(qry(mid,r)>i)L=mid;
				else R=mid;
			}
			for(int j=L+1; j<l; j++)a[++k]=j;
			ans[L]=i,l=L;
		}
		else
		{
			int L=r,R=n,mid;
			while(L+1<R)
			{
				mid=L+R>>1;
				if(qry(l,mid)>i)R=mid;
				else L=mid;
			}
			for(int j=r+1; j<R; j++)a[++k]=j;
			ans[R]=i,r=R;
		}
		int x=qry(l,r);
		for(int j=i+1; j<x; j++)ans[a[k--]]=j;
		i=x-1;
	}
	return ans;
}
