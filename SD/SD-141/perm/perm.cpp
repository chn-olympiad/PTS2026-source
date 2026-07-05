#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t)
{
	return;
}
vector<int> answer;
int flag[30005],op[30005];
vector<int> perm(int n)
{
	answer.clear();
	for(int i=0;i<n;i++)
	{
		flag[i]=1;
	}
	for(int i=0;i<n;i++)
	{
		op[i]=n;
	}
	int i;
	int g=0x3f3f3f3f;
	for(i=1;i<n;i++)
	{
		int u=query(i,n-1);
		if(u==0)
		{
			flag[0]=0;
			op[i-1]=0;
			break;
		}
		if(u!=g)
		{
			op[i-1]=u;
			flag[u]=0;
		}
		g=u;
	}
	if(flag[0]==0)
	{
		g=0x3f3f3f3f;
		for(int j=n-2;j>=i-1;j--)
		{
			int u=query(0,j); 
			if(u!=g)
			{
				flag[u]=0;
				op[j+1]=u;
			}
			g=u;
		}
		int l=1;
		for(int i=0;i<n;i++)
		{
			if(op[i]==n)
			{
				while(flag[l]==0&&l<n)
				{
					l++;
				}
				flag[l]=0;
				op[i]=l;
			}
		}
	}
	else
	{
		op[n-1]=0;
		flag[0]=0;
		int l=1;
		for(int i=0;i<n;i++)
		{
			if(op[i]==n)
			{
				while(flag[l]==0&&l<n)
				{
					l++;
				}
				flag[l]=0;
				op[i]=l;
			}
		}
	}
	for(int i=0;i<n;i++)
	{
		answer.push_back(op[i]);
	}
	return answer;
}
