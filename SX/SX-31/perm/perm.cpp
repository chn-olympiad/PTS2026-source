#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int mn,poin,l,r;
bool vis[40000];
int a[40000];

struct node
{
	int l,r,mn,mx;
};
bool operator<(const node &a,const node &b)
{
	return a.mn>b.mn;
}
priority_queue<node>q;
void init(int c, int t)
{
	poin=c;
}
int boun(int x,int n);

std::vector<int> perm(int n)
{
	vector<int> s;
	int zhi=0;
	l=0,r=n-1;
	while(l!=r)
	{
		int mid=(l+r)/2;
		if(query(l,mid)>0)
		{
			r=mid;
		}
		else
		{
			l=mid+1;
		}
	}
	zhi=l;
	a[zhi]=0;
	vis[0]=1;
	for(int i=1;i<n;)
	{
		if((i=boun(i,n))==-1)break;
	}
	stack<int> st;
	while(!q.empty())
	{

		node x=q.top();
		q.pop();
		for(int i=x.mn;i<=x.mx;i++)
		{

			if(!vis[i])st.push(i);
		}
		for(int i=x.l;i<=x.r;i++)
		{
			if(a[i]==0&&!st.empty())
			{

				a[i]=st.top();vis[a[i]]=1;
				st.pop();
			}
		}
	}
	for(int i=0;i<n;i++)
	{
		if(!vis[i])st.push(i);
	}
	for(int i=0;i<n;i++)
	{
		if(i==zhi)continue;
		if(a[i]==0)
		{
			a[i]=st.top();
			st.pop();
		}
	}
	for(int i=0;i<n;i++)
	{
		s.push_back(a[i]);
	}
	return s;
}

int boun(int x,int n)
{
	node rang;
	int lef=query(0,r);
	if(lef>x)
	{
		for(int i=l-1;i>=0;i--)
		{
			if((lef=query(i,r))>x)
			{
				a[i]=x;
				vis[x]=1;
				rang.l=i;
				rang.r=l-1;
				rang.mn=mn;
				rang.mx=lef-1;
				mn=lef;
				if(rang.l!=rang.r)q.push(rang);
				l=i;
				return lef;
			}
		}
	}
	else
	{
		for(int i=r+1;i<n;i++)
		{
			if((lef=query(l,i))>x)
			{
				a[i]=x;
				vis[x]=1;
				rang.r=i;
				rang.l=r+1;
				rang.mn=mn;
				rang.mx=lef-1;
				mn=lef;
				if(rang.l!=rang.r)q.push(rang);
				r=i;
				return lef;
			}
		}
	}return -1;
}