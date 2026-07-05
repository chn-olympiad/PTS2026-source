//GZ-019 贵阳市第三实验中学 刘明远 
#include<bits/stdc++.h>
#include "perm.h"

void init(int c,int t);
std::vector<int> perm(int n);

void init(int c,int t)
{
	return ;
}

std::vector<int> perm(int n)
{
	std::vector<int> ans(n);
	for(int i=0;i<n;i++)
		ans[i]=-1;
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(query(l,mid)==0)
		{
			l=mid+1;
		}
		else{
			r=mid;
		}
	}
	ans[l]=0;
	for(int i=1;i<n;i++)
	{
		int mx=query(l,r);
		if(mx>i)
		{
			for(int j=l;j<=r&&i<mx;j++)
				if(ans[j]==-1)
					ans[j]=i++;
		}
		int lp,rp;
		bool f=(query(0,r)>i);
		if(l==0&&r==n-1) continue;
		else if(l==0||!f){
			lp=r+1,rp=n-1;
			while(lp<rp)
			{
				int mid=(lp+rp)>>1;
				if(query(l,mid)>i){
					rp=mid;
				}
				else{
					lp=mid+1;
				}
			}
			ans[rp]=i;
			r=rp;
		}
		else if(r==n-1||f){
			lp=0,rp=l-1;
			while(lp<rp)
			{
				int mid=(lp+rp+1)>>1;
				if(query(mid,r)>i){
					lp=mid;
				}
				else{
					rp=mid-1;
				}
			}
			ans[lp]=i;
			l=lp;
		}
	}
	return ans;
}
