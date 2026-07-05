#include <bits/stdc++.h>
#include "perm.h"
#define pb push_back
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef long double ldb;
using namespace std;

const int N=30005;
int n;
int a[N];
unordered_map<int,int>ans[N];
set<int>nowp;
vector<int>re;

int ask(int l,int r)
{
	if(ans[l].count(r)) return ans[l][r];
	return ans[l][r]=query(l-1,r-1);
}

int testid;
void init(int c, int t) {
	testid=c;
    return;
}

int mktr(int l,int r)
{
	if(l==r) return l;
	int mid=l+r>>1;
	if(ask(l,mid)>0) return mktr(l,mid);
	return mktr(mid+1,r);
}
int findpos0()
{
	if(9<=testid && testid<=10) return 1;
	return mktr(1,n);
}
int findl(int sl,int sr,int num)
{
	int l=1,r=sl-1,s;
	while(l<=r)
	{
		int mid=l+r>>1;
		if(ask(mid,sr)>num) l=mid+1,s=mid;
		else r=mid-1;
	}
	return s;
}
int findr(int sl,int sr,int num)
{
	int l=sr+1,r=n,s;
	while(l<=r)
	{
		int mid=l+r>>1;
		if(ask(sl,mid)>num) r=mid-1,s=mid;
		else l=mid+1;
	}
	return s;
}
vector<int> perm(int nn) {
	n=nn;
	for(int i=0;i<=n;i++) ans[i].clear();
	nowp.clear();
	
	int pos0=findpos0();
	int l,r;
	l=r=pos0;
	for(int i=1;i<=n;i++) nowp.insert(i);
	nowp.erase(pos0);
	a[pos0]=0;
	
	if(11<=testid && testid<=12)
	{
		for(int i=1;i<n;i++)
		{
			int flag=0;
			if(l>1)
			{
				if(ask(l-1,r)>i) 
				{
					flag=1;
					a[--l]=i;
				}
			}
			if(!flag)
			{
				a[++r]=i;
			}
		}
	}
	else
	{
		for(int i=1;i<n;i++)
		{
			if(ask(l,r)>i)
			{
				int now=*nowp.upper_bound(l);
				nowp.erase(now);
				a[now]=i;
				continue;
			}
			
			int now;
			if(ask(1,r)>i) now=findl(l,r,i),l=now;
			else now=findr(l,r,i),r=now;
			a[now]=i;
			nowp.erase(now);
		}
	}
	
	re.clear();
	for(int i=1;i<=n;i++) re.pb(a[i]);
	return re;
}
