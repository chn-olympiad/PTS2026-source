#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;
void init(int c,int t)
{
	return;
}
int qs(int l,int r)
{
	if(l>r)swap(l,r); 
	return query(l-1,r-1);
}
int a[N];
vector<int>perm(int n)
{
	if(n==1){return {0};}
	for(int i=1;i<=n;i++)a[i]=-1;
	int qtime=0;
	int pos0=0,pos1=0; 
	int L=1;
	int R=n;
	if(qs(1,1)!=0)
	{
		pos0=1;
	}
	else
		while(L<=R)
		{
			qtime++;
			int mid=(L+R)>>1;
			if(qs(1,mid)!=0)
			{
				pos0=mid;
				R=mid-1;
			}
			else
			{
				L=mid+1; 
			}
		}
	if(qs(1,pos0)!=1)
	{
		L=1;
		R=pos0-1;
		if(pos0!=1&&qs(pos0-1,pos0)!=1)
			pos1=pos0-1;
		else
			while(L<=R)
			{
				qtime++;
				int mid=(L+R)>>1;
				if(qs(mid,pos0)!=1)
				{
					pos1=mid;
					L=mid+1;
				}
				else
				{
					R=mid-1;
				}
			}
	}
	else
	{
		L=pos0+1;
		R=n;
		if(pos0!=n&&qs(pos0,pos0+1)!=1)
			pos1=pos0+1;
		else
			while(L<=R)
			{
				qtime++;
				int mid=(L+R)>>1;
				if(qs(pos0,mid)!=1)
				{
					pos1=mid;
					R=mid-1;
				}
				else
				{
					L=mid+1;
				}
			}
	}
	a[pos1]=1;
	a[pos0]=0;
	int l=min(pos0,pos1);
	int r=max(pos0,pos1);
	int nw=2;
	int aL=qs(l,r);
	while(1)
	{
		qtime++;
		int nq=aL-1;
		if(nq>=nw)
		{
			for(int i=l;i<=r;i++)
			{
				if(a[i]==-1)
				{
					a[i]=nw;
					nw++;
				}
				if(nw>nq) break;
			}
		}nq++;
		if(nq==n)break;
		if(qs(1,r)!=nq)
		{
			L=1;
			R=l-1;
			bool vis=0;
			int LL=qs(l-1,r);
			if(LL!=nq)
			{
				aL=LL;
				l--;
				vis=1;
			}
			if(!vis)
				while(L<=R)
				{
					qtime++;
					int mid=(L+R)>>1;
					LL=qs(mid,r);
					if(LL!=nq)
					{
						aL=LL;
						l=mid;
						L=mid+1;
					}
					else
					{
						R=mid-1;
					}
				}
			a[l]=nq;
			nw++;
		}
		else
		{
			L=r+1;
			R=n;
			bool vis=0;
			int LL=qs(l,r+1);
			if(LL!=nq)
			{
				aL=LL;
				r++;
				vis=1;
			}
			if(!vis)
				while(L<=R)
				{
					int mid=(L+R)>>1;
					qtime++;
					LL=qs(l,mid);
					if(LL!=nq)
					{
						aL=LL; 
						r=mid;
						R=mid-1;
					}
					else
					{
						L=mid+1;
					}
				}
			a[r]=nq;
			nw++;
		}
	}
	vector<int>res;
	for(int i=1;i<=n;i++)res.push_back(a[i]);
	return res;
}
