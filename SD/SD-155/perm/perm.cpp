#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>
#include <map>
#include <vector>
#include "perm.h"
#define ll long long
using namespace std;
//int query(int l,int r);
int csd;
void init(int c,int t)
{
	csd=c;
}
std::vector<int> ans;
int a[30010];
int b[30010];
int vis[30010],numvis[30010];

//int query(int l,int r)
//{
//	if(r==1) return 1;
//	if(r==2) return 2;
//	if(r==3) return 4;
//	if(r==4) return 5;
//	if(r==5) return 6;
//}


std::vector<int> perm(int n)
{
	ans.clear();
	for(int i=0;i<=n;i++)
	{
		a[i]=b[i]=vis[i]=numvis[i]=0;
	}
	if(csd==9 || csd==10)
	{
		a[0]=1;
		vis[0]=numvis[0]=1;
		int l=1;
		for(int i=1;i<n;i++)
		{
			a[i]=query(0,i);
		}
		for(int i=1;i<n;i++)
		{
			if(a[i]!=a[i-1])
			{
				b[i]=a[i-1];
				vis[i]=1;
				numvis[b[i]]=1;
				for(int j=1;j<i;j++)
				{
					while(numvis[l] && l<=b[i]) l++;
					if(!vis[j] && !numvis[l] && l<=b[i])
					{
						vis[j]=1;
						numvis[l]=1;
						b[j]=l;
					}
				}
			}
		}
		for(int j=1;j<n;j++)
		{
			while(numvis[l]) l++;
			if(!vis[j] && !numvis[l])
			{
				vis[j]=1;
				numvis[l]=1;
				b[j]=l;
			}
		}
		for(int i=0;i<n;i++)
		{
//			cout<<b[i]<<endl;
			ans.push_back(b[i]);
		}
		return ans;
	}
//	else if(csd==11 || csd==12)
//	{
//		int mid,l=0,r=n-1;
//		while(l<r)
//		{
//			mid=(l+r)/2;
//			if()
//		}
//	}
}
