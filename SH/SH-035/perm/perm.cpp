#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c,t,l,r,p;
bool flag,use[30100];
int top,maxx;
void init(int c1, int t1) {
	c=c1;t=t1;
    return;
}
std::vector<int> perm(int n) {
	flag=0;
	l=0;r=n-1;
	top=n-1;
	memset(use,0,sizeof(use));
	vector<int> ans(n);
	ans[0]=query(1,n-1);
	ans[n-1]=query(0,n-2);
	use[ans[0]]=1;
	use[ans[n-1]]=1;
	if(ans[0]<ans[n-1])
	{
		flag=0;
		r--;
		maxx=ans[n-1]-1;
	}
	else
	{
		flag=1;
		l++;
		maxx=ans[0]-1;
	}
	while(l<r)
	{
		if(!flag)
		{
			p=query(l,r-1);
			if(p>maxx)
			{
				while(use[top])
					top--;
				ans[r]=top;
				top--;
				r--;
			}
			if(p<=maxx)
			{
				ans[r]=p;
				use[p]=1;
				if(ans[l]<ans[r])
				{
					maxx=p-1;
					r--;
				}
				else
				{
					flag=1;
					maxx=ans[l]-1;
					l++;
				}
			}
		}
		else
		{
			p=query(l+1,r);
			if(p>maxx)
			{
				while(use[top])
					top--;
				ans[l]=top;
				top--;
				l++;
			}
			if(p<=maxx)
			{
				ans[l]=p;
				use[p]=1;
				if(ans[r]<ans[l])
				{
					maxx=p-1;
					l++;
				}
				else
				{
					flag=0;
					maxx=ans[r]-1;
					r--;
				}
			}
		}
	}
    return ans;
}
