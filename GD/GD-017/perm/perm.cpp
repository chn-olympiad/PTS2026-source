#include "perm.h"

#include <iostream>
#include <cstdio>
#include <vector>

using namespace std;

namespace Exber
{

const int S=30005;

int a[S],pos[S];

inline int get(int l,int r)
{
	return query(l-1,r-1);
}

inline void init(int c,int t)
{
	return;
}

inline vector<int> perm(int n)
{
	for(int i=1;i<=n;i++) a[i]=-1;
	int lst=n,p0=1;
	for(int i=n-1;i>=1;i--)
	{
		int x=get(1,i);
		if(x<lst) a[i+1]=lst=x;
		if(x==0)
		{
			p0=i+1;
			break;
		}
	}
	if(p0==1) a[1]=0;
	lst=n;
	for(int i=2;i<=p0;i++)
	{
		int x=get(i,n);
		if(x<lst) a[i-1]=lst=x;
	}
	vector<int> pot;
	for(int i=0;i<n;i++) pos[i]=0;
	for(int i=1;i<=n;i++) if(a[i]!=-1) pos[a[i]]=i;
	int l=p0,r=p0;
	for(int i=0;i<n;i++)
	{
		if(pos[i]!=0)
		{
			while(l>pos[i])
			{
				l--;
				if(a[l]==-1) pot.push_back(l);
			}
			while(r<pos[i])
			{
				r++;
				if(a[r]==-1) pot.push_back(r);
			}
		}
		else a[pot.back()]=i,pot.pop_back();
	}
	vector<int> res;
	for(int i=1;i<=n;i++) res.push_back(a[i]);
	return res;
}

}

void init(int c, int t) {
	Exber::init(c,t);
    return;
}
std::vector<int> perm(int n) {
	return Exber::perm(n);
}
