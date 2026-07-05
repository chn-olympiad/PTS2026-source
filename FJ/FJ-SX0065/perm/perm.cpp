#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
unordered_map<int,int>pp;
int que(int l,int r)
{
	if(pp.count(l*3e4+r)) return pp[l*3e4+r];
	return pp[l*3e4+r]=query(l,r);
}
void init(int c, int t)
{
	return;
}
std::vector<int> perm(int n)
{
	vector<int>res(n);
	for(int i=0;i<n;i++) res[i]=-1;
	pp.clear();
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(que(l,mid)) r=mid;
		else l=mid+1;
	}
	int ln=l,rn=l,now=1; res[ln]=0;
	while(now<n)
	{
		if(ln&&que(0,rn)>now)
		{
			l=0; r=ln-1;
			while(l<r)
			{
				int mid=(l+r+1)>>1;
				if(que(mid,rn)>now) l=mid;
				else r=mid-1;
			}
			res[l]=now; ln=l;
		}
		else
		{
			int l=rn+1,r=n-1;
			while(l<r)
			{
				int mid=(l+r)>>1;
				if(que(ln,mid)>now) r=mid;
				else l=mid+1;
			}
			res[r]=now; rn=r;
		}
		int mx=que(ln,rn);
		for(int i=now+1,j=ln;i<mx;i++)
		{
			while(res[j]>-1) j++;
			res[j]=i;
		}
		now=mx;
	}
	return res;
}
