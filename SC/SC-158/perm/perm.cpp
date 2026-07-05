#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int d1[N];
int d2[N];
void init(int c,int t)
{
	return;
}
vector <int> perm(int n)
{
	vector <int> p(n);
	for(int i=0;i<n;i++) p[i]=-1;
	for(int i=0;i<n-1;i++) d1[i]=query(0,i);
	d1[n-1]=n;
	for(int i=1;i<n;i++) d2[i]=query(i,n-1);
	d2[0]=n;
	int l,r;
	for(int i=0;i<n;i++)
	{
		if(d1[i]!=0) {l=r=i;p[i]=0;break;}
	}
	for(int i=1;i<n;i++)
	{
		bool f1=0,f2=0;
		if(d1[r]>i) f1=1;
		if(d2[l]>i) f2=1;
		if(f1&&f2)
		{
			for(int j=l;j<=r;j++)
			{
				if(p[j]==-1) {p[j]=i;break;}
			}
		}
		else if(f1)
		{
			int ll=0,rr=l;
			while(ll<rr)
			{
				int mid=(ll+rr)>>1;
				if(d2[mid]>i) ll=mid+1;
				else rr=mid;
			}
			l=ll-1;p[ll-1]=i;
		}
		else
		{
			int ll=r+1,rr=n-1;
			while(ll<rr)
			{
				int mid=(ll+rr)>>1;
				if(d1[mid]<=i) ll=mid+1;
				else rr=mid;
			}
			r=ll;p[ll]=i;
		}
	}
	return p;
}