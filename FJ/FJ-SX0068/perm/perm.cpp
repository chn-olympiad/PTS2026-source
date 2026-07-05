// Wow!

#include "perm.h"
#include <bits/stdc++.h>

// int query(int l,int r);
constexpr int N=4e4;

void init(int C,int T)
{
	// 
}

int pre[N],suf[N];
std::bitset<N> vis;

std::vector<int> perm(int n)
{
	std::vector<int> ans(n,-1);
	std::fill(pre,pre+n,0);
	std::fill(suf,suf+n,0);
	vis.reset();
	int p0=0;
	for(int i=0;i<n;i++)
	{
		pre[i]=query(i+1,n-1);
		if(!pre[i]){p0=i;break;}
	}
	for(int i=n-1;i>p0;i--)
	{
		suf[i]=query(0,i-1);
	}
	std::vector<std::tuple<int,int,int>> inr;
	for(int i=0,j;i<p0;i=j)
	{
		for(j=i;pre[j]==pre[i]&&j<p0;j++);
		if(j-i>1)inr.emplace_back(pre[i],i+1,j-1);
		ans[i]=pre[i];
		vis[ans[i]]=true;
	}
	for(int i=n-1,j;i>p0;i=j)
	{
		for(j=i;suf[j]==suf[i]&&j>p0;j--);
		if(i-j>1)inr.emplace_back(suf[i],j+1,i-1);
		ans[i]=suf[i];
		vis[ans[i]]=true;
	}
	ans[p0]=0;
	// fprintf(stderr,"%d\n",p0);
	// for(int i:ans)fprintf(stderr,"%d ",i);
	vis[0]=true;
	std::sort(inr.begin(),inr.end(),std::greater<std::tuple<int,int,int>>());
	// int tot=0;
	// for(auto[w,l,r]:inr)fprintf(stderr,"(%d %d %d)\n",w,l,r),tot+=r-l+1;
	// fprintf(stderr,"tot=%d\n",tot);
	int cur=0;
	for(int i=n-1;~i;i--)
	{
		if(!vis[i])
		{
			// assert(cur<inr.size());
			auto&[w,l,r]=inr[cur];
			// assert(i>w);
			ans[l]=i,l++;
			if(l>r)cur++;
		}
	}
	// fprintf(stderr,"\n");
	// for(int i:ans)fprintf(stderr,"%d ",i);
	return ans;
}