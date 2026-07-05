#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int num,l,r,C;
void init(int c,int t)
{
	C=c;
	return;
}
vector<int>spB(int n,int st)
{
	vector<int>ans(n,-1);
	ans[st]=0;
	bool fx=1;
	while(r-l+1<n)
	{
		if(r+1<n&&query(l,r+1)>num)r++,ans[r]=num,num++;
		else l--,ans[l]=num,num++;
	}
	return ans;
}
vector<int>perm(int n)
{
	l=0,r=n-1;
	vector<int>ans(n,-1);
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(query(l,mid))r=mid;
		else l=mid+1;
	}
	ans[l]=0,num=1;
	if(C==11||C==12)return spB(n,l);
	while(num<n)
	{
		int L=r+1,R=n-1,an=-1,tmp=0;
		while(L<=R)
		{
			int mid=(L+R)>>1,ttmp=query(l,mid);
			if(ttmp>num)an=mid,R=mid-1,tmp=ttmp;
			else L=mid+1;
		}
		if(an!=-1)
		{
			ans[an]=num;
			int k=l;
			for(int j=num+1; j<tmp; j++)
			{
				while(ans[k]!=-1)k++;
				ans[k]=j;
			}
			num=tmp;
			r=an;
			continue;
		}
		L=0,R=l-1,an=-1,tmp=0;
		while(L<=R)
		{
			int mid=(L+R)>>1,ttmp=query(mid,r);
			if(ttmp>num)an=mid,L=mid+1,tmp=ttmp;
			else R=mid-1;
		}
		if(an!=-1)
		{
			ans[an]=num;
			int k=r;
			for(int j=num+1; j<tmp; j++)
			{
				while(ans[k]!=-1)k--;
				ans[k]=j;
			}
			num=tmp;
			l=an;
			continue;
		}
	}
	return ans;
}
