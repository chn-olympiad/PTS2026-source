#include "perm.h"
#include <bits/stdc++.h>
using ll=long long;
using namespace std;
using pii=pair<int,int>;
const int N=3e4+5;

void init(int c,int t)
{
    return ;
}

int p0;
int pre[N],suf[N];
int pos[N];
int l[N],r[N];
int res[N];
vector<pii> L[N];
	
vector<int> perm(int n)
{
	for(int i=0;i<n;i++) l[i]=0,r[i]=n-1,pre[i]=suf[i]=0;
	for(int i=0;i<n;i++) pos[i]=-1,res[i]=-1,L[i].clear();
	p0=0;
	for(int i=n-2;i>=0;i--)
	{
		pre[i]=query(0,i);
		if(!pre[i]) {p0=i+1;break;}
	}
	for(int i=1;i<=p0;i++)
		suf[i]=query(i,n-1);
	for(int i=p0;i<n;i++)
	{
		int pp=i-1>=0?pre[i-1]:0;
		if(pre[i]!=pp)
		{
			pos[pp]=i;
			for(int j=pp+1;j<pre[i];j++) r[j]=min(i,r[j]);
			l[pre[i]]=min(l[pre[i]],i+1);
		}
	}
	for(int i=p0;i>=1;i--)
	{
		int pp=suf[i+1];
		if(suf[i]!=pp)
		{
			pos[pp]=i;
			for(int j=pp+1;j<suf[i];j++) l[j]=max(l[j],i);
			r[suf[i]]=max(r[suf[i]],i-1);
		}
	}
	for(int i=0;i<n;i++) 
		if(pos[i]!=-1) res[pos[i]]=i;
	for(int i=0;i<n;i++)
	{
		if(pos[i]==-1&&l[i]!=r[i])
			L[l[i]].push_back({r[i],i});
		else if(pos[i]==-1&&l[i]==r[i]) res[l[i]]=i;
	}
	priority_queue<pii,vector<pii>,greater<pii>> q;
	vector<int> ans;
	for(int i=0;i<n;i++)
	{
		for(auto x:L[i]) q.push(x);
		if(res[i]==-1)
		{
			pii u=q.top();q.pop();
			res[i]=u.second;
		}
		ans.push_back(res[i]);
	}
	return ans;
}
