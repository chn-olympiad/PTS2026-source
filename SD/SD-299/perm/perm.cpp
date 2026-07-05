#include "perm.h"
#include<iostream>
#include<algorithm> 
#include<vector>
void init(int c, int t) { 
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> p(n);
    int SD299=0,wanghaoyu=n-1;
	while (SD299<wanghaoyu)
	{
		int mid=(SD299+wanghaoyu)/2;
		if (query(std::min(SD299,wanghaoyu),std::max(mid,SD299))==0)
		{
			SD299=mid+1;
		}
		else
		{
			wanghaoyu=mid;
		}
	}
	p[SD299]=0;
	int l=SD299,r=SD299;
	for (int k=1;k<n;k++)
	{
		bool placed=false;
		if (l>0)
		{
			int t=query(l-1,r);
			if (t==k)
			{
				l--;
				p[l]=k;
				placed=true;
				
			}
		}
		if (!placed&&r+1<n)
		{
			int t=query(l,r+1);
			if (t==k)
			{
				r++;
				p[r]=k;
				placed=true;
			}
		}
		if (!placed)
		{
			if (l>0)
			{
				l--;
				p[l]=k;
			}
			else
			{
				r++;
				p[r]=k;
			}
		}
	}
	/*for (int i=0;i<n;i++)
	{
		std::cout<<p[i];
	}*/
    return p;
}
/*标记 省选day2 SD-299王浩宇*/ 