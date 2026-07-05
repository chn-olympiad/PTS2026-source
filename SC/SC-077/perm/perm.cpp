#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
vector<int> a;
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
	a.clear();
	for(int i=0;i<n;i++)	a.push_back(0);
	int tmp=1;
	int tp=0;
	for(int i=0;i<n;i++)
	{
		if(query(i,i)==1)
		{
			tp=i;
			break;
		}	
	}	
	int l=tp,r=tp;
	while(1)
	{
		bool flag=0;
		for(int i=l-1;i>=0;i--)
		{
			int res=query(i,r);
			if(res>=tmp+1)
			{
				l=i;
				a[i]=tmp;
				int t=tmp+1;
				for(int j=l;j<=r;j++)
				{
					if(t==res)	break;
					if(a[j]==0&&j!=tp)	a[j]=t,t++;
				}	
				tmp=t;
				flag=1;
				break;
			}
		}
		if(flag==0)
		{
			for(int i=r+1;i<n;i++)
			{
				int res=query(l,i);
				if(res>=tmp+1)
				{
					r=i;
					a[i]=tmp;
					int t=tmp+1;
					for(int j=l;j<=r;j++)
					{
						if(t==res)	break;
						if(a[j]==0&&j!=tp)	a[j]=t,t++;
					}
					tmp=t;
					break;
				}
			}
		}
		if(tmp==n)	break;
	}
	return a;
}