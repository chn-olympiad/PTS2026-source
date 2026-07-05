#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int taskid,T,pos0;

void init(int c,int t)
{
	taskid=c,T=t;
	return;
}
vector<int> perm(int n)
{
	vector<int> ans;
	int a[30005];
	bool vis[30010];
	memset(a,-1,sizeof(a));
	memset(vis,0,sizeof(vis));
	set<int> ep;
	for(int i=0;i<n;i++)ep.insert(i);
	vis[0]=1;
	if(taskid>8&&taskid<=10)pos0=0;
	else
	{
		int l=0,r=n-1;
		while(l<r)
		{
			int mid=(l+r)>>1;
			int x=query(l,mid);
			if(x>0){
				r=mid;
			}
			else l=mid+1;
		}
		pos0=r;
	}
	a[pos0]=0;
	ep.erase(pos0);
	int st=pos0,ed=pos0;
	for(int i=1;i<n;)
	{
		int l=0,r=n-(ed-st)-2,last;
		while(l<r)
		{
			int mid=(l+r)>>1;
			int len=mid-l;
			int p,x;
			int pl=l,pr=r;
			if(l>=st)pl+=ed-st+1;
			if(r>=st)pr+=ed-st+1;
			if(pl+len<st)
			{
				p=pl+len;
				x=query(p,max(pr,ed));
				if(x<=i)r=mid-1;
				else 
				{
					if(l==mid)
					{
						int tmp;
						if(pr<st)tmp=query(pr,ed);
						else tmp=query(st,pr);
						if(tmp<=i)r=mid;
						else l=mid+1;
						break;
					}
					l=mid;
				}
			}
			else
			{
				p=mid;
				if(p>=st)p+=ed-st+1;
				x=query(min(pl,st),p);
				if(x<=i)l=mid+1;
				else r=mid;
			}
		}
		if(r>=st)r+=ed-st+1;
		if(r<st){
			last=query(r,ed);
			for(int j=i;j<last;j++)
			{
				auto p=ep.lower_bound(r);
				a[*p]=j;
				ep.erase(p);
			}
		}
		else{
			last=query(st,r);
			for(int j=i;j<last;j++)
			{
				auto p=ep.upper_bound(r);
				p--;
				a[*p]=j;
				ep.erase(p);
			}
		}
		st=min(st,r);
		ed=max(ed,r);
		i=last;
	}
	for(int i=0;i<n;i++)ans.push_back(a[i]);
	return ans;
}
