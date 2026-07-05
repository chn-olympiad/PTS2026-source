#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int a[N],vis[N];
void init(int c,int t)
{
	return;
}
vector<int>perm(int n)
{
	vector<int>ans;
	int now=n-1,l=0,r=n-1,x=query(1,n-1),y=query(0,n-2),id0=0,id1=0;
	for(int i=0;i<n;i++)vis[i]=0;
	while(l<r)
	{
		if(max(x,y)==1&&min(x,y)==0)
		{
			a[l]=x,a[r]=y,vis[0]=vis[1]=0;
			for(int i=l+1;i<r;i++)
			{
				while(now>=0&&vis[now])now--;
				a[i]=now,vis[now]=1;
			}
			break;
		}
		if(x<y)
		{
			int w=0;
			a[r]=y,vis[y]=1,r--;
			while(l<r)
			{
				w=query(l,r-1);
				if(w==y)
				{
					while(vis[now])now--;
					vis[now]=1,a[r]=now,r--;
				}
				else break;
			}
			y=w;
		}
		else
		{
			int w=0;
			a[l]=x,vis[x]=1,l++;
			while(l<r)
			{
				w=query(l+1,r);
				if(w==x)
				{
					while(vis[now])now--;
					vis[now]=1,a[l]=now,l++;
				}
				else break;
			}
			x=w;
		}
	}
	for(int i=0;i<n;i++)ans.push_back(a[i]);
	return ans;
}
