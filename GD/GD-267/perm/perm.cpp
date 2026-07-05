#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
struct node{
	int l,r,id;
}s[30005];
int f[30005];
int fid(int a){return f[a]==a?a:f[a]=fid(f[a]);}
std::vector<int> perm(int n) {
	std::vector<int>ans;
	std::vector<int>q;
	std::vector<int>h;
	ans.resize(n);
	q.resize(n);
	h.resize(n);
	int B=log2(n);
	for(int i=0;i<n;i++) ans[i]=-1;
	for(int i=0;i<n;i++) q[i]=-1;
	for(int i=0;i<=n;i++) f[i]=i;
	for(int i=n-2;i>=0;i--)
	{
		h[i+1]=query(0,i);
		if(h[i+1]==0)
		{
			for(int j=0;j<=i;j++) h[j]=0;
			break;
		}
		
		h[std::max(0,i-B)+1]=query(0,std::max(0,i-B));
		for(int j=std::max(0,i-B)+1;j<i;j++)
		{
			if(h[j-1+1]==h[i+1]) h[j+1]=h[i+1];
			else
			{
				h[j+1]=query(0,j);
				if(h[j+1]==0)
				{
					for(int jj=0;jj<=j;jj++) h[jj]=0;
					i=-1;
					break;
				}
			}
		}
		i-=B;
	}
	h[0]=0;
	for(int i=1;i<n;i++) if(h[i]>0) q[i-1]=0;
	for(int i=1;i<n;i++)
	{
		if(q[i-1]==-1) q[i-1]=query(i,n-1);
		
		if(q[std::min(n-1,i+B)-1]==-1) q[std::min(n-1,i+B)-1]=query(std::min(n-1,i+B),n-1);
		for(int j=std::min(n-1,i+B)-1;j>i;j--)
		{
			if(q[j+1-1]==q[i-1]) q[j-1]=q[i-1];
			else
			{
				if(q[j-1]==-1) q[j-1]=query(j,n-1);
			}
		}
		i+=B;
	}
	q[n-1]=0;
	for(int i=0;i<n;i++) s[i].l=0,s[i].r=n-1,s[i].id=i;
	
	long long lst=n;
	for(int i=0;i<n;i++)
	{
		if(q[i]!=lst)
		{
			for(int j=q[i]+1;j<lst;j++)
			{
				s[j].l=std::max(s[j].l,i+1);
			}
			s[q[i]].l=s[q[i]].r=i;
		}
		lst=q[i];
	}
	
	lst=n;
	for(int i=n-1;i>=0;i--)
	{
		if(h[i]!=lst)
		{
			for(int j=h[i]+1;j<lst;j++)
			{
				s[j].r=std::min(s[j].r,i-1);
			}
			s[h[i]].l=s[h[i]].r=i;
		}
		lst=h[i];
	}
	std::sort(s,s+n,[](node x,node y){return x.r-x.l==y.r-y.l?x.l<y.l:x.r-x.l<y.r-y.l;});
	for(int i=0;i<n;i++)
	{
		ans[fid(s[i].l)]=s[i].id;
		f[fid(s[i].l)]=fid(fid(s[i].l)+1);
	}
	
    return ans;
}
