#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
vector<int> a;
int bx[30005],jl[30005],yx=0;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	yx=0;
	a.clear();
	for (int i=0;i<n;i++)
	{
		a.push_back(-1);
		jl[i]=0;
	}
	a[0]=query(1,n-1);
	a[n-1]=query(0,n-2);
	jl[a[0]]=1;
	jl[a[n-1]]=1;
	int l=1,r=n-2,dl=a[0],dr=a[n-1];
	while(l<=r)
	{
		if (dl<dr)
		{
			int k=query(l-1,r-1);
			//cout<<l-1<<" "<<r-1<<" "<<k<<endl;
			if (k!=dr)
			{
				jl[k]=1;
				a[r]=k;
				dr=k;
			}
			r=r-1;
		}
		else
		{
			int k=query(l+1,r+1);
			//cout<<l+1<<" "<<r+1<<" "<<k<<endl;
			if (k!=dl)
			{
				jl[k]=1;
				a[l]=k;
				dl=k;
			}
			l=l+1;
		}
	}
	int sy=0;
	for (int i=0;i<n;i++)
	{
		if (a[i]==-1)
		{
			while(jl[sy]==1)
			{
				sy=sy+1;
			} 
			a[i]=sy;
			jl[sy]=1;
		}
		else
		{
			sy=a[i]+1;
		}
	}
	return a;
}
