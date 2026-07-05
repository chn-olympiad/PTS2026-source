#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int as[30001],l,r,x,y,bs[30001],a,b;
vector<int>re;

void init(int c, int t)
{
	return;
}

std::vector<int> perm(int n)
{
	l=n-2,r=1;re.clear();
	for(int i=0;i<n;i++)bs[i]=0;
	a=x=as[n-1]=query(0,l);
	b=y=as[0]=query(r,n-1);
	bs[x]=bs[y]=1;
	for(int i=n-1;l>=r;)
	{
		if(a<b)
		{
			r++;
			y=query(r,n-1);
			if(y<b)
			{
				as[r-1]=y;
				bs[y]=1;
				b=y;
			}
			else
			{
				for(;bs[i];i--);
				as[r-1]=i;
				bs[i]=1;
			}
		}
		else
		{
			l--;
			x=query(0,l);
			if(x<a)
			{
				as[l+1]=x;
				bs[x]=1;
				a=x;
			}
			else
			{
				for(;bs[i];i--);
				as[l+1]=i;
				bs[i]=1;
			}
		}
	}
	for(int i=0;i<n;i++)
	{
		re.push_back(as[i]);
	}
	return re;
}
