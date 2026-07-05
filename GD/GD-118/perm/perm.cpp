#include "perm.h"
#include<bits/stdc++.h>
#define file(NAME)\
	freopen(NAME".in","r",stdin);\
	freopen(NAME".out","w",stdout);
#define ll long long
#define pb push_back
#define rep(i,x,y) for(int i=x,y_=y;i<=y_;i++)
#define per(i,x,y) for(int i=y,x_=x;i>=x_;i--)
using namespace std;
mt19937 rnd(123456789);

int id;
void init(int c,int t)
{
	id=c;
	return;
}
int dvd(int x,int y)
{
	if(x==y) return x;
	int mid=(x+y)/2;
	if(query(x,mid)==0) return dvd(mid+1,y);
	else return dvd(x,mid);
}
vector<int> a,d;
int l,r,c;
void go_l(int v)
{
	while(c+1<v)
	{
		int x=query(--l,r);
		if(x!=c+1)
		{
			a[l]=c+1;
			rep(i,c+2,x-1) a[d.back()]=i,d.pop_back();
			c=x-1;
		}
		else d.pb(l);
	}
}
void go_r(int v)
{
	while(c+1<v)
	{
		int x=query(l,++r);
		if(x!=c+1)
		{
			a[r]=c+1;
			rep(i,c+2,x-1) a[d.back()]=i,d.pop_back();
			c=x-1;
		}
		else d.pb(r);
	}
}
const int N=3e4+5;
int s[N],t[N],bz[N],le[N],ri[N],hl,hr;
vector<int> perm(int n)
{
	a.clear(),a.resize(n,-1),d.clear();
	int p;
	if(id==9||id==10) p=0;
	else p=dvd(0,n-1);
	l=r=p,c=0,a[p]=0;

	while(l!=0||r!=n-1)
	{
		if(l==0) {go_r(c+2);continue;}
		if(r==n-1) {go_l(c+2);continue;}
		if(rnd()&1)
		{
			int v=query(0,r);
			if(v>c+1)
			{
				go_l(v);
				if(r<n-1) go_r(v+1);
			}
			else go_r(c+2);
		}
		else
		{
			int v=query(l,n-1);
			if(v>c+1)
			{
				go_r(v);
				if(l>0) go_l(v+1);
			}
			else go_l(c+2);
		}
	}
	return a;
}