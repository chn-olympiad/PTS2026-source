#include <bits/stdc++.h>
#include "perm.h"
int T;
void init(int c, int t)
{
	T=t;
}
std::vector<int> perm(int n)
{
	T--;
	std::vector<int> v(n), b(n);//答案，映射 
	for(int i = 0; i<n; i++)
	{
		v[i]=-1;
		b[i]=-1;
	}
	int pre=n, zero;//很显然，query(0, n-1)=n
	for(int i = n-2; i>=0; i--)
	{
		int now = query(0, i);
		if(now!=pre)//很简单，now!=pre是为什么 
		{
			v[i+1]=now;//缺了now 
			b[now]=i+1;
			if(now==0)
			{
				zero=i+1;
				break;
			}
		}
		if(i==0)
		{
			zero=0;
			b[0]=0;
			v[0]=0;
		}
		pre=now;
	}
	pre=n;
	for(int i = 1; i<=zero; i++)
	{
		int now = query(i, n-1);
		if(now!=pre)//很简单，now!=pre是为什么
		{
			v[i-1]=now;//缺了now 
			b[now]=i-1;
		}
		pre=now;
	}
	//保证query次数==n
	int l = zero, r = zero, lnow = zero, rnow=zero;
	for(int i = 1; i<n; i++)
	{
		if(b[i]!=-1 && b[i]<b[0])
		{
			l=b[i];
		}
		else if(b[i]!=-1 && b[i]>b[0])
		{
			r=b[i];
		}
		else
		{
			while(l<=lnow && v[lnow]!=-1)
			{
				lnow--;
			}
			while(r>=rnow && v[rnow]!=-1)
			{
				rnow++;
			}
			if(lnow>=l)
			{
				v[lnow]=i;
			}
			else
			{
				v[rnow]=i;
			}
		}
	}
	return v;
}
