#include "perm.h"
void init(int c,int t)
{
	
}
std::vector<int> prem(int n)
{
	bool vis[30005];
	int pre[30005],nxt[30005];
	std::vector<int>ans(n);
	for(int i=0;i<n;i++)
	{
		pre[i]=i-1;
		nxt[i]=i+1;
	}
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(query(l,mid))r=mid;
		else l=mid+1;
	}
	ans[l]=0;
	int t=1;
	while(t<n)
	{
		if(l==0||query(0,r)>t)
		{
			while(1)
			{
				int tt=query(--l,r);
				if(tt>t)
				{
					int ttt=l;
					for(int i=t;i<tt;i++)
					{
						ans[ttt]=i;
						pre[nxt[ttt]]=pre[ttt];
						if(pre[ttt]>-1)nxt[pre[ttt]]=nxt[ttt];
						ttt=nxt[ttt];
					}
					t=tt;
					break;
				}
			}
		}
		else
		{
			while(1)
			{
				int tt=query(l,++r);
				if(tt>t)
				{
					int ttt=r;
					for(int i=t;i<tt;i++)
					{
						ans[ttt]=i;
						pre[nxt[ttt]]=pre[ttt];
						nxt[pre[ttt]]=nxt[ttt];
						ttt=pre[ttt];
					}
					t=tt;
					break;
				}
			}
		}
	}
	return ans;
}
