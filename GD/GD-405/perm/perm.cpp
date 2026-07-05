#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define ir(i,a,b) for(int i=b;i>=a;i--)
#define re return 
using namespace std;
void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    vector<int> ans(n);
    vector<int> vis(n);
    vector<int> pos(n);
    vector<int> rec;
    set<int> un;
    rep(i,0,n-1) pos[i]=-1,ans[i]=-1,vis[i]=0,un.insert(i);
    int mex=0,j=0;
    int z=0,L=-1,R=n,q;
	int flag=0;
    while(L+1<R)
    {
    	int M=L+R>>1;
    	q=query(0,M);
    	if(q>0) R=M,flag=q;
    	else L=M;
	}
	z=R;
	L=R=z;
	ans[z]=0;
	un.erase(z);
	un.insert(-1);
	un.insert(n);
	mex=1;
	L=R=z;
	mex=query(z,n-1);
	while(L!=0)
	{
		L--;
		q=query(L,n-1);
		if(q>mex)
		{
			ans[L]=mex;
			un.erase(L);
			mex=q;
		}
	}
	mex=flag;
	while(R!=n-1)
	{
		R++;
		q=query(0,R);
		if(q>mex)
		{
			ans[R]=mex;
			un.erase(R);
			mex=q;
		}
	}
	rep(i,0,n-1) if(ans[i]!=-1) pos[ans[i]]=i;
	rep(i,0,n-1)
	{
		if(pos[i]!=-1)
		{
			rec.push_back(i);
		}
	}
	int last=0;
	j=0;
	vector<int> b(n+10);
	int tot=0;
	rec.push_back(n);
	rep(i,1,rec.size()-2)
	{
		L=pos[rec[i-1]];
		R=pos[rec[i]];
		q=query(min(L,R),max(L,R));
		
		if(rec[i+1]==q)
		{
			auto it=un.lower_bound(min(L,R));
			tot=0;
			while((*it)<=max(L,R))
			{
				while(j!=n and pos[j]!=-1) j++;
				ans[*it]=j;
				pos[j]=*it;
				b[++tot]=*it;
				j++;
				it++;
			}
			rep(i,1,tot) un.erase(b[i]);
		}
	}
	j=0;
	rep(i,0,n-1)
	{
		if(pos[i]!=-1) continue;
		while(j!=n and ans[j]!=-1) j++;
		ans[j]=i;
		pos[i]=j;
	}
    re ans;
}
