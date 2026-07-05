#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int ans[30005];
vector<int> vc;
void init(int c,int t)
{
	return;
}
std::vector<int> perm(int n){
	int L,R;
	for(int i=1;i<=n;i++) ans[i]=-1;
    int l=1,r=n,mid;
    int k;
    while(l<r)
    {
    	mid=l+r>>1;
    	k=query(l-1,mid-1);
    	if(k>0) r=mid;
    	else l=mid+1;
	}
	ans[l]=0;
	L=R=l;
	int now=1;
	while(now<n)
	{
		if(R==n) k=n;
		else k=query(1-1,R-1);
		if(k>now)
		{
			//nowÔÚL×ó
			l=1,r=L-1;
			if(l==r) k++;
			while(l<r)
			{
				mid=(l+r+1)>>1;
				if(mid==1&&R==n) k=n;
				else k=query(mid-1,R-1);
				if(k>now) l=mid;
				else r=mid-1;
			}
			for(int i=l;i<R;i++)
			{
				if(now<k&&ans[i]==-1)
				{
					ans[i]=now;
					now++;
				}
				if(now>=k) break;
			}
			L=l;
		}
		else
		{
			//nowÔÚLÓÒ 
			l=R+1;r=n;
			if(l==r) k++;
			while(l<r)
			{
				mid=l+r>>1;
				if(L==1&&mid==n) k=n;
				else k=query(L-1,mid-1);
				if(k>now) r=mid;
				else l=mid+1;
			}
			for(int i=r;i>L;i--)
			{
				if(now<k&&ans[i]==-1)
				{
					ans[i]=now;
					now++;
				}
				if(now>=k) break;
			}
			R=r;
		}
	}
	
	for(int i=1;i<=n;i++) vc.push_back(ans[i]);
	return vc;
}
