#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){}
const int N=5e4+5;
bool vis[N];
int ans[N],id[N],p0;
int qry(int l,int r)
{
	if(l>r)return 1;
	if(p0&&(l>p0||r<p0))return 1;
	return query(l-1,r-1)+1;
}
vector<int>perm(int n)
{
	memset(ans,0,sizeof(ans));
	memset(vis,0,sizeof(vis));
	int pos=n,val=qry(1,n-1);
	p0=0;
	ans[n]=val;
	while(1)
	{
		if(val==1)
		{
			p0=pos;
			break;
		}
		int l=pos-1,xx;
		while(1)
		{
			xx=qry(1,l-1);
			if(xx==val)l--;
			else break;
		}
		ans[l]=xx;
		pos=l,val=xx;
		if(xx==1)
		{
			p0=l;
			break;
		}
	}
	if(p0>1)
	{
		pos=1,val=qry(2,n);
		ans[1]=val;
		while(1)
		{
			int l=pos+1,xx;
			while(1)
			{
				xx=qry(l+1,n);
				if(xx==val)l++;
				else break;
			}
			ans[l]=xx;
			pos=l,val=xx;
			if(xx==1)break;
		}
	}
	int cnt=0;
	for(int i=1;i<=n;i++)if(ans[i])id[++cnt]=i,vis[ans[i]]=1;
	sort(id+1,id+cnt+1,[](int x,int y){return ans[x]>ans[y];});
	int now=n;
	for(int x=1;x<=cnt;x++)
	{
		int i=id[x];
		if(i<p0)
		{
			int lst;
			for(int j=i+1;;j++)if(ans[j])
			{
				lst=j;
				break;
			}
			for(int j=i+1;j<lst;j++)
			{
				while(vis[now])now--;
				ans[j]=now--;
			}
		}
		if(i>p0)
		{
			int lst;
			for(int j=i-1;;j--)if(ans[j])
			{
				lst=j;
				break;
			}
			for(int j=i-1;j>lst;j--)
			{
				while(vis[now])now--;
				ans[j]=now--;
			}
		}
	}
	vector<int>ret(n);
	for(int i=1;i<=n;i++)ret[i-1]=ans[i]-1;
	return ret;
}
