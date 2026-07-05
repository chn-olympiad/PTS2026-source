#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t)
{
	return;
}
int p[30010];
set<int> s;
vector<int> perm(int n)
{
	s.clear();
	int l,r;
	int L=0,R=n+1;
	for(int i=1;i<=n;i++) s.insert(i);
	while(L+1<R)
	{
		int mid=(L+R)/2;
		if(query(0,mid-1)) R=mid;
		else L=mid;
	}
	for(int i=1;i<=n;i++) p[i]=0;
	l=R,r=R;s.erase(R);
	for(int i=1;i<n;i++)
		if(query(0,r-1)>i)
		{
			int L=0,R=l+1;
			while(L+1<R)
			{
				int mid=(L+R)/2;
				if(query(mid-1,r-1)>i) L=mid;
				else R=mid;
			}
			if(L==l)
			{
				int id=(*(s.lower_bound(l)));
				p[id]=i;
				s.erase(id);
			}
			else l=L,p[L]=i,s.erase(L);
		}
		else
		{
			int L=r,R=n+1;
			while(L+1<R)
			{
				int mid=(L+R)/2;
				if(query(l-1,mid-1)>i) R=mid;
				else L=mid;
			}
			r=R,p[R]=i,s.erase(R);
		}
	vector<int> x;
	for(int i=1;i<=n;i++) x.push_back(p[i]);
	return x;
}
