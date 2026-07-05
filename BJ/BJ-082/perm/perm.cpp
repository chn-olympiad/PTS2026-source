#include<bits/stdc++.h>
#include "perm.h"

void init(int c, int t)
{
    return;
}
int a[30005];
bool vis[30005],vis2[30005];
struct Seg
{
	int l,r,mx;
	bool operator<(Seg o)
	{
		if(mx!=o.mx)return mx<o.mx;
		if(l!=o.l)return l<o.l;
		return r<o.r;
	}
}seg[600005];
bool solve(int n,int p)
{
	if(p>n)
	{
		int lst=0,tot=1;
		for(int i=0;i<n;i++)vis2[i]=false;
		for(int i=1;i<=n;i++)
		{
			lst=0;
			for(int j=i;j<=n;j++)
			{
				tot++;
				vis2[a[j]]=true;
				while(vis2[lst])lst++;
				if(lst!=seg[tot].mx)return false;
			}
			for(int j=i;j<=n;j++)
				vis2[a[j]]=false;
		}
		return true;
	}
	for(int i=0;i<n;i++)
	{
		if(vis[i])continue;
		vis[i]=true;
		a[p]=i;
		if(solve(n,p+1))
		{
			vis[i]=false;
			return true;
		}
		vis[i]=false;
	}
	return false;
}
std::vector<int> perm(int n)
{
	std::vector<int>per;per.clear();
	int tot=1;
	for(int i=1;i<=n;i++)a[i]=-1;
	for(int i=0;i<n;i++)vis[i]=false;
	bool tag=false;
	if(n>10&&query(n-1,n-1)==1)
	{
		a[n]=0;
		tag=true;
	}
	for(int i=1;i<=n;i++)
	{
		for(int j=i;j<=n;j++)
		{
			if(tot==600000)break;
			tot++;
			if(!tag)
			{
				seg[tot].l=i,seg[tot].r=j;
				seg[tot].mx=query(i-1,j-1);
			}
			else
			{
				seg[tot].l=n-j+1,seg[tot].r=n-i+1;
				seg[tot].mx=query(n-j,n-i);
				// std::cout<<n-j<<' '<<n-i<<' '<<seg[tot].mx<<std::endl;
			}
		}
		if(tot==600000)break;
	}
	if(n<=10)
	{
		solve(n,1);
		for(int i=1;i<=n;i++)per.push_back(a[i]);
		return per;
	}
	std::sort(seg+1,seg+tot+1);
	int l=1,r=n,mx=n+1;
	seg[0].mx=-1;
	for(int i=1;i<=tot;i++)
	{
		if(seg[i].mx!=seg[i-1].mx||seg[i].l>r)
		{
			if(l!=1)a[l-1]=mx;
			if(r!=n)a[r+1]=mx;
			// std::cout<<mx<<' '<<l<<' '<<r<<'\n';
			vis[mx]=true;
			l=seg[i].l,r=seg[i].r,mx=seg[i].mx;
		}
		else
		{
			l=std::min(l,seg[i].l);
			r=std::max(r,seg[i].r);
		}
	}
	if(l!=1)a[l-1]=mx;
	if(r!=n)a[r+1]=mx;
	// std::cout<<mx<<' '<<l<<' '<<r<<'\n';
	vis[mx]=true;
	int lst=0;
	if(!tag)
	{
		for(int i=1;i<=n;i++)
		{
			while(vis[lst])lst++;
			if(a[i]!=-1)per.push_back(a[i]);
			else vis[lst]=true,per.push_back(lst);
		}
	}
	else
	{
		for(int i=n;i>=1;i--)
		{
			while(vis[lst])lst++;
			if(a[i]==-1)vis[lst]=true,a[i]=lst;
		}
		for(int i=1;i<=n;i++)per.push_back(a[i]);
	}
	// for(int i=1;i<=n;i++)std::cout<<per[i-1]<<' ';std::cout<<std::endl;
    return per;
}