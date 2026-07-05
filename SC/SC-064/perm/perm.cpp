#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

vector<int>v;
set<int>s;
void init(int c, int t) {return;}
std::vector<int> perm(int n) {
	v.clear();
    v.resize(n);
    s.clear();
    int l=0,r=n-1,mid=0;
    while(l<=r)
    {
    	mid=(l+r)>>1;
    	if(query(0,mid)>0) r=mid-1;
    	else l=mid+1;
	}
	int pos=l,lst=1;
	l=pos,r=pos;
	while(l||r!=n-1)
	{
		bool flag=0;
		if(!l) flag=1;
		else if(!r) flag=0;
		else
		{
			if(query(0,r)!=lst) flag=0;
			else flag=1;
		}
		if(flag)
		{
			while(r!=n-1)
			{
				int x=query(l,r+1);
				if(x!=lst)
				{
					r++;
					v[r]=lst++;
					for(int i=lst;i<x;i++)
					{
						int y=*s.begin();
						s.erase(y);
						v[y]=lst++;
					}
					break;
				}
				s.insert(++r);
			}
		}else
		{
			while(l!=0)
			{
				int x=query(l-1,r);
				if(x!=lst)
				{
					l--;
					v[l]=lst++;
					for(int i=lst;i<x;i++)
					{
						int y=*s.begin();
						s.erase(y);
						v[y]=lst++;
					}
					break;
				}
				s.insert(--l);
			}
		}
	}
    return v;
}