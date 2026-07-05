#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int id,T;

void init(int c, int t) {
	id=c;
	T=t;
    return;
}

map<pair<int,int> ,int > mp;

int qu(int l,int r)
{
	if (mp.find({l,r})!=mp.end()) return mp[{l,r}];
	mp[{l,r}]=query(l,r);
	return mp[{l,r}];
}

set<int> use;

std::vector<int> perm(int n) {
    vector<int> ans;
    use.clear();
    mp.clear();
    for (int i=0;i<n;i++) ans.push_back(-1);
    for (int i=0;i<n;i++) use.insert(i);
    
    if (id==11||id==12)
    {
    	int zero,j;
    	for (j=n-1;j>=1&&qu(0,j-1)!=0;j--)
    	{
    		ans[j]=qu(0,j-1);
		}
		zero=j;
		for (int i=0;i<zero;i++)
		{
			ans[i]=qu(i+1,n-1);
		}
		for (int i=0;i<n;i++)
		{
			if (ans[i]==-1) ans[i]=0;
		}
		return ans;
	}
    
    int l=0,r=n-1,mid;
    while (l<r)
    {
    	mid=(l+r)>>1;
    	if (qu(0,mid)==0) l=mid+1;
    	else r=mid;
	}
	int zero=l;
	ans[zero]=0;
	use.erase(zero);
	int L=zero,R=zero;
	for (int i=1;i<n;i++)
	{
		if (qu(L,R)>i)
		{
			ans[*(use.upper_bound(L))]=i;
			use.erase(use.upper_bound(L));
			continue;
		}
		l=1;
		r=max(L,n-1-R);
		while (l<r)
		{
			mid=(l+r)>>1;
			if (qu(max(0,L-mid),min(n-1,R+mid))==i) l=mid+1;
			else r=mid;
		}
		if (qu(L,min(n-1,R+l))>i)
		{
			ans[R+l]=i;
			use.erase(R+l);
			R=R+l;
		}
		else
		{
			ans[L-l]=i;
			use.erase(L-l);
			L=L-l;
		}
	}
    return ans;
}
