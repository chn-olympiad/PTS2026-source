#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,w,ww,s,l,r,mid,zd,mq,a[30005],b[30005],c[30005],t[30005];
vector<int> an;
void init(int c,int t)
{
	C=c;
    return;
}
int find(int x)
{
	if(t[x]!=x)t[x]=find(t[x]);
	return t[x];
}
vector<int> perm(int n)
{
	an.clear();
	if(C==9||C==10)
	{
		an.push_back(0);
		w=1;
		for(int i=1;i<n;i++)
		{
			s=query(0,i);
			if(s>w)
			{
				ww=w;
				while(++w<s)an.push_back(w);
				an.push_back(ww);
			}
		}
//		for(int i=0;i<an.size();i++)cout<<an[i]<<' ';
//		cout<<'\n';
		return an;
	}
	if(C==11||C==12)
	{
		w=0;
		for(int i=0;i<n;i++)
		{
			t[i]=0;
			a[i]=query(0,i);
		}
		for(int i=n-1;i>=0;i--)
		{
			a[i]=a[i-1];
			if(a[i])t[a[i]]=1;
			else
			{
				a[i]=w;
				t[w]=1;
				while(t[w])w++;
			}
		}
		for(int i=0;i<n;i++)an.push_back(a[i]);
//		for(int i=0;i<an.size();i++)cout<<an[i]<<' ';
//		cout<<'\n';
		return an;
	}
	for(int i=0;i<=n;i++)
	{
		c[i]=a[i]=b[i]=-1;
		t[i]=i;
//		cout<<a[i]<<' ';
	}
	a[n-2]=query(0,n-2);
	c[n-1]=zd=a[n-2];
	t[c[n-1]]=find(c[n-1]+1);
	mq=l=0;
	while(mq<zd)
	{
		r=n-2;
		while(l<r)
		{
			mid=(l+r)>>1;
			if(a[mid]==-1)a[mid]=query(0,mid);
			if(a[mid]>mq)r=mid;
			else l=mid+1;
		}
		c[l]=mq;
		t[mq]=find(mq+1);
		if(a[l]==-1)a[l]=query(0,l);
		mq=a[l];
//		cout<<l+1<<' '<<query(0,l-1)<<" "<<query(0,l)<<" "<<query(0,l+1)<<'\n';
	}
	b[n-1]=query(n-1,n-1);
	zd=b[n-1];
	mq=n+1,l=1;
	while(mq>zd)
	{
		r=n-1;
		while(l<r)
		{
			mid=(l+r)>>1;
			if(b[mid]==-1)b[mid]=query(mid,n-1);
			if(b[mid]<mq)r=mid;
			else l=mid+1;
		}
		if(b[l]==-1)b[l]=query(l,n-1);
		mq=b[l];
		c[l-1]=mq;
		t[mq]=find(mq+1);
//		cout<<mq<<" "<<zd<<'\n';
	}
//	for(int i=0;i<n;i++)cout<<c[i]<<' ';
//	cout<<'\n';
	for(int i=0,j;i<n;i++)
	{
//		cout<<c[i]<<' ';
		if(c[i]==-1)
		{
			j=i;
			while(c[j]==-1)j++;
			w=find(max(c[i-1],c[j])+1);
			while(j>i)
			{
				j--;
				c[j]=w;
				t[w]=find(w+1);
				w=find(w+1);
			}
		}
		an.push_back(c[i]);
	}
//	cout<<'\n';
//	for(int i=0;i<an.size();i++)cout<<an[i]<<' ';
//	cout<<'\n';
	return an;
}
