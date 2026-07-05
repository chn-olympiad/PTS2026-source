#include "perm.h"
#include<bits/stdc++.h>

using namespace std;
vector<int> vec;
int n,vis[30010],a[30010];
vector<int> perm(int n)
{
	for(int i=0;i<n;i++) vis[i]=0,a[i]=-1;
	int pos;
	for(int i=0;i<n;i++)
	{
		if(query(i,i)==1)
		{
			a[i]=0; vis[0]=1;
			pos=i;
			break;
		}
	}
	if(pos!=n-1&&query(pos,n-1)>1)
	{
		int last_num=1;
		for(int i=pos+1;i<n;i++)
		{
			int now=query(pos,i);
			if(now!=last_num)
			{
				a[i]=last_num; vis[last_num]=1;
				int tot=0;
				for(int j=pos;j<i;j++)
				{
					if(a[j]!=-1) continue;
					while(tot<now-1&&vis[tot]) tot++;
					if(vis[tot]) break;
					vis[tot]=1; a[j]=tot;
				}
				last_num=now;
			}
		}
		for(int i=pos-1;i;i--)
		{
			int now=query(i,n-1);
			if(now!=last_num)
			{
				a[i]=last_num; vis[last_num]=1;
				int tot=0;
				for(int j=n-1;j>=i;j--)
				{
					if(a[j]!=-1) continue;
					while(tot<now-1&&vis[tot]) tot++;
					if(vis[tot]) break;
					vis[tot]=1; a[j]=tot;
				}
				last_num=now;
			}
		}
	}
	else
	{
		int last_num=1;
		for(int i=pos-1;i>=0;i--)
		{
			int now=query(i,pos);
			if(now!=last_num)
			{
				a[i]=last_num; vis[last_num]=1;
				int tot=0;
				for(int j=pos+1;j>i;j--)
				{
					if(a[j]!=-1) continue;
					while(tot<now-1&&vis[tot]) tot++;
					if(vis[tot]) break;
					vis[tot]=1; a[j]=tot;
				}
				last_num=now;
			}
		}
		for(int i=pos+1;i<n-1;i++)
		{
			int now=query(0,i);
			if(now!=last_num)
			{
				a[i]=last_num; vis[last_num]=1;
				int tot=0;
				for(int j=0;j<=i;j++)
				{
					if(a[j]!=-1) continue;
					while(tot<now-1&&vis[tot]) tot++;
					if(vis[tot]) break;
					vis[tot]=1; a[j]=tot;
				}
				last_num=now;
			}
		}
	}
	for(int i=0;i<n;i++)
	{
		if(vis[i]) continue;
		for(int j=0;j<n;j++)
		{
			if(a[j]==-1)
			{
				a[j]=i;
				break;
			}
		}
	}
	vec.clear();
	for(int i=0;i<n;i++) vec.push_back(a[i]);
	return vec;
}
void init(int c,int t)
{
	return ;
}
