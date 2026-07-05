#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long LL;
void init(int c, int t)
{
	
}
map<LL,int> tb;
const LL N=3e4+10;
int F[N];
int Task(int l,int r)
{
	LL x=l*N+r;
	if(tb.find(x)!=tb.end()) return tb[x];
	return tb[x]=query(l,r);
}
int find(int x) { return F[x]==x?x:F[x]=find(F[x]); }
std::vector<int> perm(int n)
{
	tb.clear();
	vector<int> a(n,-1);
	LL l=-1,r=n,mid;
	while(l+1<r)
	{
		mid=(l+r)>>1;
		if(Task(0,mid)==0) l=mid;
		else r=mid;
	}
	for(int i=0;i<=n;i++) F[i]=i;
	l=r; a[l]=0;
	F[l]=find(l+1);
	LL x=1;
	while(l!=0||r!=n-1)
	{
		while(Task(l,r)!=Task(0,r))
		{
			l--;
			if(Task(l,r)!=x)
			{
				a[l]=x; F[l]=find(l+1);
				for(int j=find(l),k=x+1;k<Task(l,r);k++)
					a[j]=k,j=(F[j]=find(j+1));
				x=Task(l,r);
			}
		}
		if(x==n) break;
		while(Task(l,r)<=x)
		{
			r++;
			if(Task(l,r)!=x)
			{
				a[r]=x; F[r]=find(r+1);
				for(int j=find(l),k=x+1;k<Task(l,r);k++)
					a[j]=k,j=(F[j]=find(j+1));
				x=Task(l,r);
				if(Task(0,r)>x||x==n) break;
			}
		}
	}
	return a;
}
