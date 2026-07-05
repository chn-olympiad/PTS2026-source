//SN-0031 何昊雨铮 西安铁一中国际合作学校
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t)
{
    return;
}
vector<int>perm(int n)
{
	int L,R,l,r,mid,now;
	vector<int>ve;
	set<int>s;
	ve.clear();
	s.clear();
	for(int i=0;i<n;i++)
	{
		ve.push_back(0);
		s.insert(i);
	}
	L=0,R=n-1;
	while(L<R)
	{
		mid=L+R>>1;
		if(query(L,mid))
			R=mid;
		else
			L=mid+1;
	}
	s.erase(L);
	for(int i=1;i<n;i++)
	{
		if(query(L,R)>i)
			now=*s.lower_bound(L);
		else if(query(L,n-1)>i)
		{
			l=R+1,r=n-1;
			while(l<r)
			{
				mid=l+r>>1;
				if(query(L,mid)>i)
					r=mid;
				else
					l=mid+1;
			}
			now=R=r;
		}
		else
		{
			l=0,r=L-1;
			while(l<r)
			{
				mid=l+r>>1;
				if(query(mid+1,R)>i)
					l=mid+1;
				else
					r=mid;
			}
			now=L=l;
		}
		s.erase(now);
		ve[now]=i;
	}
    return ve;
}

