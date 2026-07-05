#include "perm.h"
#include<bits/stdc++.h> 
using namespace std;
void init(int c,int t){return;}
vector<int> perm(int n)
{
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout); 
	vector<int> a;
	a.resize(n+1);
	for(int i=0;i<n;i++) a[i]=n;
	set<int> s;
	for(int i=0;i<n;i++) s.insert(i);
	for(int i=0;i<n;i++)
	{
		int lx=0;			
		for(int j=i;j<n;j++)
		{
			int x=query(i,j);
			if(x!=lx&&a[j]==n) a[j]=lx,s.erase(lx);
			lx=x;
		}
	}
	for(int i=n-1;i>=0;i--)
	{
		int lx=0;
		for(int j=i;j>=0;j--)
		{
			int x=query(j,i);
			if(x!=lx&&a[j]==n) a[j]=lx,s.erase(lx);
			lx=x;	
		}
	}
	for(int i=0;i<n;i++)
	{
		if(a[i]==n)
		{
			int x=*s.begin();
			a[i]=x;
			s.erase(x);
		}
	}
	return a;
}
