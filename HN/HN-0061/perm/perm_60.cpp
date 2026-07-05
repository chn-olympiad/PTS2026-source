#include <algorithm>
#include <iostream>
#include <vector>
#include <set>
#include <map>
#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n)
{
	std::vector<int> p(n,-1);
	std::map<std::pair<int,int>,int> tp={{{0,n-1},n}};
	auto Query=[&tp](int l,int r)
	{
		if(tp.count({l,r}))
			return tp[{l,r}];
		return tp[{l,r}]=query(l,r);
	};
	int l=0,r=n-1,mid;
	while(l<r)
	{
		mid=(l+r)>>1;
		int q=Query(l,mid);
		if(q==0) l=mid+1;
		else r=mid;
	}
	p[l]=0;
	r=l;
	int dir=(Query(0,r)?-1:1);
	for(int last=1;l!=0||r!=n-1;dir*=-1)
	{
		if(dir==-1&&l==0) continue;
		if(dir==1&&r==n-1) continue;
		int mex=(dir==-1?Query(0,r):Query(l,n-1)),now=last;
		while(now!=mex)
		{
			if(dir==-1) l--;
			else r++;
			now=Query(l,r);
			if(now!=last)
				for(int x=(dir==-1?l:r),v=last;v<now;x-=dir)
				{
					if(p[x]!=-1) continue;
					// std::cerr<<x<<' '<<v<<'\n';
					p[x]=v++;
				}
			last=now;
		}
	}
	int max=*std::max_element(p.begin(),p.end());
	for(int i=0;i<n;i++)
		if(p[i]==-1)
			p[i]=++max;
	return p;
}
