#include<iostream>
#include<cstring>
#include<algorithm>
#include "perm.h"
#include<vector>

using namespace std;

const int N=3e4+10;

int C,T;
int a[N],q[N][2];
bool st[N];

void init(int c,int t)
{
	C=c,T=t;
	return;
}

std::vector<int> perm(int n)
{
	for(int i=0;i<=n;i++)a[i]=-1,q[i][0]=q[i][1]=st[i]=0;
	// int l=1,r=n-2,cnt=2;
	// a[0]=query(1,n-1);
	// a[n-1]=query(0,n-2);
	// while(cnt<n&&l<=r)
	// {
	// 	if(a[l-1]>a[r+1])
	// 	{
	// 		bool flag=0;
	// 		for(;l<n&&l<=r;l++)
	// 		{
	// 			q[l+1][0]=query(l+1,r+1);
	// 			cnt++;
	// 			if(q[l+1][0]!=q[l][0])
	// 			{
	// 				flag=1;
	// 				a[l]=q[l+1][0];
	// 				st[a[l]]=1;
	// 			}
	// 			else if(flag)
	// 			{
	// 				break;
	// 			}
	// 		}
	// 	}
	// 	else
	// 	{
	// 		bool flag=0;
	// 		for(;r>=0&&l<=r;r--)
	// 		{
	// 			q[r-1][1]=query(l-1,r-1);
	// 			cnt++;
	// 			if(q[r-1][1]!=q[r][1])
	// 			{
	// 				flag=1;
	// 				a[r]=q[r-1][1];
	// 				st[a[r]]=1;
	// 			}
	// 			else if(flag)
	// 			{
	// 				break;
	// 			}
	// 		}
	// 	}
	// }
	int x=0,cnt=0;
	q[0][0]=n;
	for(;x<n-1;x++)
	{
		if(cnt>=n)break;
		q[x+1][0]=query(x+1,n-1);
		cnt++;
		if(q[x+1][0]!=q[x][0])
		{
			a[x]=q[x+1][0];
			st[q[x+1][0]]=1;
		}
		if(q[x+1][0]==0)break;
	}
	x=n-1;
	q[n-1][1]=n;
	if(cnt<n)
	{
		for(;x>0;x--)
		{
			if(cnt>=n)break;
			q[x-1][1]=query(0,x-1);
			cnt++;
			if(q[x-1][1]!=q[x][1])
			{
				a[x]=q[x-1][1];
				st[q[x-1][1]]=1;
			}
		}
	}
	for(int i=0,j;i<n;i++)
	{
		if(a[i]==-1)
		{
			j=max(q[i][0],q[i][1])+1;
			while(st[j])j++;
			st[j]=1;
			a[i]=j;
		}
	}
	std::vector<int> res;
	for(int i=0;i<n;i++)res.push_back(a[i]);
	return res;
}
