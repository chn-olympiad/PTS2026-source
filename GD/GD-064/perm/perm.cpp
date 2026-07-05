#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	vector<int>A(n,-1),vs(n,0);
	int ls=-1,p=-1,z=0;
	for(int i=0;i<n-1;i++)
	{
		int u=query(i+1,n-1);
		if(u!=ls)
		{
			ls=A[i]=u;
			if(!u)
			{
				p=i;
				break;
			}
		}
	}
	if(p==-1)
		p=n-1,A[p]=0;
	ls=-1;
	for(int i=n-1;i>p;i--)
	{
		int u=query(0,i-1);
		if(u!=ls)
			ls=A[i]=u;
	}
	set<int>s;
	for(int i=0;i<n;i++)
		s.insert(i);
	for(int i=0;i<n;i++)
		if(A[i]!=-1)
			s.erase(A[i]);
	for(int i=0,j=0;i<p;i=j)
	{
		j=i+1;
		while(A[j]==-1)
			++j;
		for(int k=i+1;k<j;k++)
		{
			int u=*s.lower_bound(A[i]);
			A[k]=u,s.erase(u);
		}
	}
	for(int i=n-1,j=n-1;i>p;i=j)
	{
		j=i-1;
		while(A[j]==-1)
			--j;
		for(int k=j+1;k<i;k++)
		{
			int u=*s.lower_bound(A[i]);
			A[k]=u,s.erase(u);
		}
	}
	return A;
}
