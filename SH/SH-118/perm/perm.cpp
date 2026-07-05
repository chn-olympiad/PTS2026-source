#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
map<pair<int,int>,int> mp;
void init(int c,int t)
{
	return;
}
int q(int x,int y)
{
	if(mp.find({x,y})!=mp.end())
	    return mp[{x,y}];
	mp[{x,y}]=query(x,y);
	return mp[{x,y}];
}
int find0(int n)
{
	int l=0,r=n-1,mid,res=0;
	while(l<=r)
	{
		mid=(l+r)>>1;
		if(q(0,mid)!=0)
		{
			res=mid;
			r=mid-1;
		}
		else l=mid+1;
	}
	return res;
}
int findi_right(int left,int right,int n,int i)
{
	int l=right+1,r=n-1,mid,res=right+1;
	while(l<=r)
	{
		mid=(l+r)>>1;
		if(q(left,mid)>i)
		{
			res=mid;
			r=mid-1;
		}
		else l=mid+1;
	}
	return res;
}
int findi_left(int left,int right,int n,int i)
{
	int l=0,r=left-1,mid,res=left-1;
	while(l<=r)
	{
		mid=(l+r)>>1;
		if(q(mid,right)>i)
		{
			res=mid;
			l=mid+1;
		}
		else r=mid-1;
	}
	return res;
}
std::vector<int> perm(int n)
{
	std::vector<int> ans;
	mp.clear();
	mp[{0,n-1}]=n;
	for(int i=0;i<=n-1;i++)
	    ans.push_back(-1);
	int left=find0(n),right,emp;
	ans[left]=0;
	right=emp=left;
	for(int i=0;i<=n-1;i++)
	    if(i!=left) mp[{i,i}]=0;
	for(int i=1;i<=n-1;i++)
	{
		while(ans[emp]!=-1&&emp<n-1) emp++;
		if(q(left,right)>i)
		    ans[emp]=i;
		else
		{
			if(q(left,n-1)>i)
			{
				right=findi_right(left,right,n,i);
				ans[right]=i;
			}
			else
			{
				left=findi_left(left,right,n,i);
				ans[left]=i;
				emp=left+1;
			}
		}
	}
	return ans;
}
