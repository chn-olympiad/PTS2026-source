#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
map<array<int, 2>, int>mp;
int Query(int l, int r)
{
	if(mp.count({l, r}))return mp[{l, r}];
	return mp[{l, r}]=query(l, r);
}
void init(int c, int t)
{
}
vector<int> perm(int n)
{
	vector<int> res(n, -1), L(n, 0), R(n, n-1);
	vector<int> pre(n, 0), suf(n, 0);
	mp.clear();
	mp[{0, n-1}]=n;
	int x=0;
	for(int i=__lg(n-1); ~i; i--)
	{
		if(Query(0, x+(1<<i))==0)x+=1<<i;
	}
	if(x==0)
	{
		if(query(0, 0)==0)x=1;
	}
	else x++;
	L[0]=R[0]=x;
	int lst=0;
	int X=Query(0, n-2);
	for(int i=x; i<n; i++)
	{
		if(i==n-1)pre[i]=n;
		else pre[i]=Query(0, i);
		if(lst==pre[i])continue;
		L[lst]=R[lst]=i;
		for(int j=lst+1; j<pre[i]; j++)
		{
			L[j]=max(L[j], 0);
			R[j]=min(R[j], i);
		}
		lst=pre[i];
		if(pre[i]==X)
		{
			L[lst]=R[lst]=n-1;
			break;
		}
	}
	X=Query(1, n-1);
	lst=0;
	for(int i=x; ~i; i--)
	{
		if(i==0)suf[i]=n;
		else suf[i]=Query(i, n-1);
		if(lst==suf[i])continue;
		L[lst]=R[lst]=i;
		for(int j=lst+1; j<suf[i]; j++)
		{
			L[j]=max(L[j], i);
			R[j]=min(R[j], n);
		}
		lst=suf[i];
		if(suf[i]==X)
		{
			L[lst]=R[lst]=0;
			break;
		}
	}
	vector<vector<array<int, 2>>>op(n);
	for(int i=0; i<n; i++)
	{
		op[L[i]].push_back({R[i], i});
	}
	for(int l=n-1; ~l; l--)
	{
		sort(op[l].begin(), op[l].end());
		for(auto [r, v] : op[l])
		{
			for(int i=r; i>=l; i--)
			{
				if(res[i]==-1)
				{
					res[i]=v;
					break;
				}
			}
		}
	}
	return res;
}