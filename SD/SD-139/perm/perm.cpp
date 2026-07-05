#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
bool flag;
void init (int c,int t)
{
	flag=(c==11||c==12);
	return;
}
int a[100020];
stack <int> k;
vector <int> ans;
vector <int> perm (int n)
{
	while (!k.empty()) k.pop(); ans.clear();
	int i,j,L,R,l,r,w,f;
	l=0,r=n-1;
	while (l<=r)
	{
		int mid=(l+r)/2;
		if (query(l,mid)>i)
		{
			r=mid-1;
			w=mid;
		}
		else l=mid+1;
	}
	a[w]=0;
	L=w;R=w;
	if (flag)
	{
		for (i=1;i<n;i++)
		{
			if (L!=0&&query(L-1,R)>i)
			{
				a[--L]=i;
			}
			else if (R!=n-1&&query(L,R+1)>i)
			{
				a[++R]=i;
			}
		}
	}
	else
	{
		for (i=1;i<n;i++)
		{
			while (i<n&&query(L,R)>i)
			{
				a[k.top()]=i;k.pop();i++;
			}
			if (i>=n) break;
			if (query(L,n-1)>i)
			{
				l=R+1;r=n-1;f=1;
			}
			if (query(0,R)>i)
			{
				l=0;r=L-1;f=2;
			}
			while (l<=r)
			{
				int mid=(l+r)/2;
				if (f==1)
				{
					if (query(L,mid)>i)
					{
						r=mid-1;
						w=mid;
					}
					else l=mid+1;
				}
				if (f==2)
				{
					if (query(mid,R)>i)
					{
						l=mid+1;
						w=mid;
					}
					else r=mid-1;
				}
			}
			a[w]=i;
			if (w<L) 
			{
				for (j=w+1;j<=L-1;j++) k.push(j);
				L=w;
			}
			if (w>R)
			{
				for (j=R+1;j<=w-1;j++) k.push(j);
				R=w;
			}
		}
	}
	for (i=0;i<n;i++) ans.push_back(a[i]);
	return ans;
}
