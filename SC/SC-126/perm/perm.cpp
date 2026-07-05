#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>
#include "perm.h"
using namespace std;
int read()
{
	char c=getchar();
	int f=1,x=0;
	while(c<'0'||c>'9')
	{
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		x=(x<<1)+(x<<3)+(c^'0');
		c=getchar();
	}
	return x*f;
}
void print(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
int C;
void init(int c,int t)
{
	C=c;
	return;
} 
std::vector<int> perm(int n)
{
	vector<int> ans;
	ans.resize(n);
	if(C==11||C==12)
	{
		vector<int> vis; 
		vis.resize(n);
		for(int i=0;i<n-1;i++)
		{
			ans[i]=query(i+1,n-1);
			vis[ans[i]]=1;
		}
		int tot=n-1;
		vis[0]=0;
		for(int i=n-1;i>=0;i--)
		{
			if(ans[i]) break;
			while(vis[tot]) tot--;
			ans[i]=tot;
			vis[tot]=true;
		}
		return ans;
	}
	int l=0,r=n-2,pos=n-1;
	if(C==9||C==10) pos=0;
	else
	{
		while(l<=r)
		{
			int mid=(l+r)/2;
			int x=query(0,mid);
			if(x) pos=mid,r=mid-1;
			else l=mid+1;
		}
	}
	int L=pos,R=pos,now=0,lst=-1;
	queue<int> q;
	while(L>0||R<n-1)
	{
		int x,p;
		if(L==0)
		{
			p=R+1;
			while(1)
			{
				x=query(L,p);
				if(x>now+1) break;
				p++;
			}
			for(int i=R+1;i<p;i++) q.push(i);
			R=p;
			lst=-1;
		}
		else if(R==n-1||lst>now+1)
		{
			p=L-1;
			while(1)
			{
				x=query(p,R);
				if(x>now+1) break;
				p--;
			}
			for(int i=p+1;i<L;i++) q.push(i);
			L=p;
		}
		else
		{
			int o=query(0,R);
			if(o==now+1)
			{
				p=R+1;
				while(1)
				{
					x=query(L,p);
					if(x>now+1) break;
					p++;
				}
				for(int i=R+1;i<p;i++) q.push(i);
				R=p;
				lst=-1;
			}
			else
			{
				p=L-1;
				while(1)
				{
					x=query(p,R);
					if(x>now+1) break;
					p--;
				}
				for(int i=p+1;i<L;i++) q.push(i);
				L=p;
				lst=o;
			}
		}
		ans[p]=now+1;
		for(int i=now+2;i<x;i++)
		{
			int u=q.front();
			q.pop();
			ans[u]=i;
		}
		now=x-1;
	}
    return ans;
}
/*
11 1
10
9 7 5 3 1 0 2 4 6 8
*/