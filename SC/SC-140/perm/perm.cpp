#include "perm.h"
#include<bits/stdc++.h>
int type_query;
const int N=1e5+10;
void init(int c,int t)
{
	type_query=c;
    return;
}
std::vector<int> ans;
int f[N],vis[N],v[20][20],a[20][20],mi[20],ma[20],an[N];
int find(int x)
{
	if(f[x]==x) return f[x];
	else return f[x]=find(f[x]);
}
int flag=0,p[N];
void dfs(int x,int n)
{
	if(flag) return;
	if(x>=n)
	{
		flag=1;for(int i=0;i<n;i++) an[i]=p[i];
		return;
	}
	for(int i=mi[x];i<=ma[x];i++)
	{
		if(v[x][i]||vis[i]) continue;
		vis[i]=1;p[x]=i;dfs(x+1,n);
		vis[i]=0;
	}
}
void change(int x)
{
	f[find(x)]=find(x+1);ans.push_back(x);
}
std::vector<int> perm(int n)
{
    for(int i=0;i<=n;i++) f[i]=i,vis[i]=0;
	memset(v,0,sizeof(v));
	ans.clear();
    if(type_query<=3)
    {
    	for(int i=0;i<n;i++) mi[i]=0,ma[i]=n-1;flag=0;
    	for(int l=0;l<n;l++)
    	{
    		for(int r=l;r<n;r++)
    		{
    			int d=query(l,r);
    			for(int i=0;i<d;i++)
    			{
    				mi[i]=std::max(mi[i],l);
    				ma[i]=std::min(ma[i],r);
				}
				for(int i=l;i<=r;i++) v[d][i]=1;
			}
		}
		dfs(0,n);
		ans.resize(n);
		for(int i=0;i<n;i++) ans[an[i]]=i;
		return ans;
	}
	int x=0;
	if(type_query==9||type_query==10) x=0;
	else
	{
		for(int i=0;i<n;i++)
		{
			if(query(i,i)!=0)
			{
				x=i;break;
			}
		}
	}
	int u=x,v=x,d=1;change(x);an[0]=x;
	for(int i=1;i<n;i++)
	{
		int l=0,r=u-1,ans=-1,po=0;
		while(l<=r)
		{
			int mid=(l+r)>>1;
			int tmp=query(mid,v);
			if(tmp!=d) l=mid+1,po=tmp,ans=mid;
			else r=mid-1;
		}
		if(ans!=-1)
		{
			u=ans;
			an[i]=ans;change(ans);
			for(int j=i+1;j<po;j++)
			{
				int x=find(u);an[j]=x;change(x);
			}
			i=po-1;d=po;
			continue;
		}
		l=v+1,r=n-1,ans=-1,po=0;
		while(l<=r)
		{
			int mid=(l+r)>>1;
			int tmp=query(u,mid);
			if(tmp!=d) r=mid-1,po=tmp,ans=mid;
			else l=mid+1;
		}
		if(ans!=-1)
		{
			v=ans;
			an[i]=ans;change(ans);
			for(int j=i+1;j<po;j++)
			{
				int x=find(u);an[j]=x;change(x);
			}
			i=po-1;d=po;
			continue;
		}
	}
	ans.resize(n);
	for(int i=0;i<n;i++) ans[an[i]]=i;
	return ans;
}