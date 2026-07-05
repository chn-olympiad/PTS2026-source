#include<bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {
    return;
}
int l,r,q_l_n;
//int cnt;
std::vector<int>ans(30010);
std::queue<int>q;
//std::map<int,std::map<int,int>>mp;
int find(int l,int r)
{
//	if(mp[l][r])return mp[l][r];
//	return mp[l][r]=query(l,r);
//	++cnt;
	return query(l,r);
}
int calc(int x,int n)
{
	if(!q_l_n)q_l_n=find(l,n-1);
	if(q_l_n>x)for(int i=r+1;i<n;i++)
	{
		if(i<n-1);
		int tmp=(i<n-1?find(l,i):q_l_n);
		if(tmp>x)
		{
			for(int j=r+1;j<i;j++)q.push(j);
			for(int j=x+1;j<tmp;j++)ans[q.front()]=j,q.pop();
			ans[i]=x;r=i;
			return tmp;
		}
	}
	else for(int i=l-1;~i;i--)
	{
		int tmp=find(i,r);
		if(tmp>x)
		{
			for(int j=l-1;j>i;j--)q.push(j);
			for(int j=x+1;j<tmp;j++)ans[q.front()]=j,q.pop();
			ans[i]=x;l=i;q_l_n=0;
			return tmp;
		}
	}
	return 0;
}
bool vis[30010];
std::vector<int> perm(int n) {
	q_l_n=0;
//	mp.clear();
    for(int i=0;i<n;i++)ans[i]=-1,vis[i]=0;
    int L=0,R=n-1,tmp=0;
    while(L<=R)
    {
    	int mid=(L+R)/2;
    	if(find(L,mid))tmp=mid,R=mid-1;
    	else tmp=mid+1,L=mid+1;
	}
	ans[tmp]=0,l=r=tmp;
	int now=1;
    while(now<n)now=calc(now,n);
    for(int i=0;i<n;i++)if(~ans[i])vis[ans[i]]=1;
    for(int i=0;i<n;i++)if(!vis[i])ans[q.front()]=i,q.pop();
    std::vector<int>res(n);
	for(int i=0;i<n;i++)res[i]=ans[i];
//	std::cout<<cnt<<'\n';
	return res;
}
/*
*/
