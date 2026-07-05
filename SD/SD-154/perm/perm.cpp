#include "perm.h"
#include<bits/stdc++.h>

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int>q(n,-1);
	int vis[n+2];
	for(int i=0;i<=n;i++)vis[i]=0;
	int l=0,L=0;
	int r=n-1,R=n-1;
	int mx=n;
	q[0]=query(1,n-1);
	q[n-1]=query(0,n-2);
	vis[q[0]]=1;
	vis[q[n-1]]=1;
	long long s=0;
	while(l<r-1)
	{
		s++;
		if(s>n+7)break;
		if(q[l]>q[r])//right
		{
			int x=query(l+2,R);
			if(x==0)
			{
			}
			if(mx<=x)
			{
				for(int i=mx+1;i<=n-1;i++)
				{
					if(vis[i]==0)
					{
						q[l+1]=i;
						vis[i]++;
						l=l+1;
						break;
					}
				}
			}
			else
			{
				if(vis[x]==0)
				{
					vis[x]++;
					q[l+1]=x;
					l=l+1;
				}
				else
				{
					for(int i=x;i<=n-1;i++)
					{
						if(vis[i]==0)
						{
							q[l+1]=i;
							vis[i]++;
							l=l+1;
							break;
						}
					}
				}
			}
		}
		else
		{
			int x=query(L,r-2);
			if(mx<=x)
			{
				for(int i=mx+1;i<=n-1;i++)
				{
					if(vis[i]==0)
					{
						q[r-1]=i;
						vis[i]++;
						r=r-1;
						break;
					}
				}
			}
			else
			{
				if(vis[x]==0)
				{
					vis[x]++;
					q[r-1]=x;
					r=r-1;
				}
				else
				{
					for(int i=x;i<=n-1;i++)
					{
						if(vis[i]==0)
						{
							q[r-1]=i;
							vis[i]++;
							r=r-1;
							break;
						}
					}
				}
			}
		}
		if((q[l]>q[r]?q[l]:q[r])<mx)
		{
			mx=(q[l]>q[r]?q[l]:q[r]);
		}
	}
	return q;
}
