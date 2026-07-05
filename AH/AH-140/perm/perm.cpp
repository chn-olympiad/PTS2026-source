#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
int find0(int n)
{
	int l=1,r=n;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(query(l-1,mid-1)!=0)
			r=mid-1;
		else
			l=mid+1;
	}
	return l;
}
int findh(int s,int l,int r,int ss)
{
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(query(s-1,mid-1)<ss)
			l=mid+1;
		else
			r=mid-1;
	}
	return l;
}
int findq(int e,int l,int r,int ss)
{
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(query(mid-1,e-1)<ss)
			r=mid-1;
		else
			l=mid+1;
	}
	return r;
}
int me[30001],ss[30001];
std::vector<int> perm(int n)
{
	for(int i=0;i<n;i++)
		ss[i+1]=-1;
	int w0=find0(n);
	int now=1,l=w0,r=w0;
	ss[w0]=0;
	while(1)
	{
		int noww,sl,sr;
		if(query(l-1,n-1)<=now)
			noww=findq(r,1,l-1,now+1),ss[noww]=now,now=query(noww-1,r-1),l=noww;
		else
			noww=findh(l,r+1,n,now+1),ss[noww]=now,now=query(l-1,noww-1),r=noww;
		sl=ss[noww]+1,sr=now-1;
		int now1=l;
		for(int i=sl;i<=sr;i++)
		{
			while(ss[now1]!=-1)
				now1++;
			ss[now1]=i;
		}
		if(l==1&&r==n)
			break;
	}
	std::vector<int> s;
	for(int i=1;i<=n;i++)
		s.push_back(ss[i]),ss[i]=-1;
	return s;
}
