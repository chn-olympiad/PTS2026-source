#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define ll long long
#define eb emplace_back
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define per(i,y,x) for(int i=(y);i>=(x);i--)
#define debug(...) fprintf(stderr,__VA_ARGS__)
int TEST;
void init(int x,int y){TEST=x;}
#define N 30005
int n,pos[N];
int ans[N];
int liml[N],limr[N];
map<pair<int,int>,int>mem;
int qry(int l,int r)
{
	if(mem.find(make_pair(l,r))!=mem.end())
		return mem[{l,r}];
	return mem[{l,r}]=query(l,r);
}
void clr()
{
	rep(i,0,n-1)
		ans[i]=pos[i]=liml[i]=limr[i]=-1;
	mem.clear();
}
vector<int>perm(int nn)
{
	n=nn;clr();
	mem[{0,n-1}]=n;
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)/2;
		if(!qry(l,mid)) l=mid+1;
		else r=mid;
	}
	int X=l;
	ans[X]=0;pos[0]=X;
	int lst=qry(X,n-1);
	per(i,X-1,0)
	{
		int x=qry(i,n-1);
		if(x!=lst)
		{
			ans[i]=lst;
			pos[ans[i]]=i;
			lst=x;
		}
	}
	int L=X;lst=1;
	rep(i,X+1,n-1)
	{
		int x=qry(L,i);
		if(x!=lst&&pos[lst]==-1)
		{
			ans[i]=lst;
			pos[ans[i]]=i;
		}
		while(1)
		{
			if(x==lst) break;
			rep(j,lst,x-1) if(pos[j]==-1)
				liml[j]=L+1,limr[j]=i-1;
			if(x<n&&pos[x]!=-1)
				L=pos[x],lst=x+1,x=qry(L,i);
			else break;
		}
	}
	set<int>s;
	rep(i,0,n-1) if(ans[i]==-1) s.insert(i);
	rep(i,0,n-1) if(pos[i]==-1)
	{
		auto it=s.lower_bound(liml[i]);
		if(it==s.end())
			return vector<int>();
		ans[*it]=i;s.erase(it);
	}
	vector<int>Ans;
	rep(i,0,n-1) Ans.eb(ans[i]);
	return Ans;
}