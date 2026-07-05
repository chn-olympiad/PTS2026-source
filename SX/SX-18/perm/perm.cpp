#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
long long x[N],mn=0,l,r,li,ri,t,e,f;
vector<int> y;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	vector<int> y;
	memset(x,0,sizeof(x));
	for(int i=1;i<=n;i++)
		y.push_back(0);
	li=0;
	ri=n-1;
	l=query(1,n-1);
	r=query(0,n-2);
	y[0]=l;
	y[n-1]=r;
	x[l]=1;
	x[r]=1;
	if(l==mn)
		mn++;
	if(r==mn)
	{
		mn++;
		if(l==mn)
			mn++;
	}
	for(e=2;e<n;e++)
	{
		if(l>r)
		{
			li++;
			t=query(li+1,n-1);
			for(;x[t];t++);
			l=t;
			y[li]=t;
			x[t]=1;
		}
		else
		{
			ri--;
			t=query(li,ri-1);
			for(;x[t];t++);
			r=t;
			y[ri]=t;
			x[t]=1;
		}
	}
    return y;
}