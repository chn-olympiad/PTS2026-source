#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int T,id=0;
set<int> s;
vector<int>a;
void init(int c,int t)
{
	if(c>=9 && c<=10) id=1;
}
std::vector<int> perm(int n)
{
	s.clear(),a.clear();
	for(int i=0;i<n;i++) a.push_back(0),s.insert(i);
	if(!id)
	{
		int l=0,r=n-1,mid,p=0,t=1;
		while(l<=r)
		{
			mid=(l+r)>>1;
			int x=query(0,mid);
			if(x>0) p=mid,t=x,r=mid-1;
			else l=mid+1;
		}
		s.erase(p);
		int lst=1;
		l=p-1,r=p+1;
		while(l>=0 || r<n)
		{
			if(lst!=t)
			{
				while(l>=0)
				{
					int x=query(l,r-1);
					if(lst!=x)
					{
						a[l]=lst;s.erase(l);
						for(int i=lst+1;i<x;i++)
						{
							auto q=s.lower_bound(l+1);
							a[*q]=i,s.erase(q);
						}
					}
					lst=x;
					--l;
					if(x==t) break;
				}
			}
			while(r<n)
			{
				int x=query(0,r);
				++r;
				if(x!=t)
				{
					a[r-1]=t;s.erase(r-1);
					lst=query(l+1,r-1);
					for(int i=t+1;i<lst;i++)
					{
						auto q=s.lower_bound(l+1);
						a[*q]=i,s.erase(q);
					}
					t=x;
					break;
				}
			}
		}
	}
	else
	{
		s.erase(0);int lst=1;
		for(int i=1;i<n;i++)
		{
			int x=query(0,i);
			if(x!=lst)
			{
				a[i]=lst,s.erase(lst);
				for(int i=lst+1;i<x;i++)
				{
					auto q=s.lower_bound(0);
					a[*q]=i,s.erase(q);
				}
			}
			lst=x;
		}
	}
	return a;
}