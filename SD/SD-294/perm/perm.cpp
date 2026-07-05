#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t)
{
	return ;
}
std::vector<int> perm(int n)
{
	std::vector<int> p(n); 
	int p0,p1;
	for(int i=0;i<=n-1;i++)
	{
		p[i]=-1;
	}
	for(int i=0;i<=n-1;i++)
	{
		int x=query(i,i);
		if(x==1)
		{
			p0=i;
			break;
		}
	}
	for(int i=p0-1;i>=0;i--)
	{
		int x=query(i,p0);
		if(x==2)
		{
			p1=i;
			break;
		}
	}
	if(!p1)
	{
		for(int i=p0+1;i<=n-1;i++)
		{
			int x=query(p0,i);
			if(x==2)
			{
				p1=i;
				break;
			}
		}
	}
	p[p0]=0,p[p1]=1;
	int l=min(p0,p1),r=max(p0,p1);
	int tmp=2;
	while(tmp<=n-1)
	{
		int f=0;
		for(int i=l-1;i>=0;i--)
		{
			int x=query(i,r);
			if(x>=tmp+1)
			{
				p[i]=tmp;
				f=1;
				l=min(i,l);
				r=max(i,r);
				break;
			}
		}
		if(!f)
		{
			for(int i=r+1;i<=n-1;i++)
			{
				int x=query(l,i);
				if(x>=tmp+1)
				{
					p[i]=tmp;
					f=1;
					l=min(i,l);
					r=max(i,r);
					break;
				}
			}
		}
		if(!f)break;
		else tmp++;
	}
	for(int i=0;i<=n-1;i++)
	{
		if(p[i]==-1)
		{
			p[i]=tmp;
			tmp++;
		}
	}
	return p;
}
