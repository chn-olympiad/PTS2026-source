#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int ans[N];
bool flag[N];
void init(int c, int t)
{
    return;
}
vector<int> perm(int n)
{
	int l,r,now=1;
	for(int i=0;i<n;i++)
	{
		flag[i]=false;
		ans[i]=-1;
		if(query(i,i)==1)
			l=r=i;
	}
	ans[l]=0;
	flag[0]=true;
	while(l>0 || r<n-1)
	{
		for(int i=l-1;i>=0;i--)
		{
			int x=query(i,r);
			if(x!=now)
			{
				ans[i]=now;
				flag[now]=true;
				now=x;
				int t=now+1;
				for(int j=i+1;j<=r && t<x;j++)
					if(ans[j]==-1)
					{
						ans[j]=t;
						flag[t++]=true;
					}
				l=i;
				break;
			}
		}
		for(int i=r+1;i<n;i++)
		{
			int x=query(l,i);
			if(x!=now)
			{
				ans[i]=now;
				flag[now]=true;
				now=x;
				int t=now+1;
				for(int j=l;j<i && t<x;j++)
					if(ans[j]==-1)
					{
						ans[j]=t;
						flag[t++]=true;
					}
				r=i;
				break;
			}
		}
	}
	now=0;
	for(int i=0;i<n;i++)
		if(ans[i]==-1)
		{
			while(flag[now])
				now++;
			ans[i]=now;
			now++;
		}
	vector<int> vt;
	vt.clear();
	for(int i=0;i<n;i++)
		vt.push_back(ans[i]);
	return vt;
}
