#include "perm.h"
#include <bits/stdc++.h>

#include<vector>
#include<cstdio>
#include<iostream>
#define lwb lower_bound
#define pb push_back
const int maxn=30005;
using namespace std;
int C;
void init(int c,int t) {C=c;}
int n,a[maxn],b[maxn],c[maxn];
vector<int>ans;
int t[maxn<<2];

void build(int p=1,int l=1,int r=n)
{
	t[p]=r-l+1;
	if (l==r) return;
	int mid=(l+r)>>1;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
}
void add(int x,int p=1,int l=1,int r=n)
{
	if (l==r) {t[p]=0;return;}
	int mid=(l+r)>>1;
	if (x<=mid) add(x,p<<1,l,mid);
	else add(x,p<<1|1,mid+1,r);
	t[p]=t[p<<1]+t[p<<1|1];
}
int check(int ll,int rr,int p=1,int l=1,int r=n)
{
	if (!t[p]) return 0;
	if (l==r) return l;
	int mid=(l+r)>>1;
	if (ll>mid) return check(ll,rr,p<<1|1,mid+1,r);
	if (rr<=mid) return check(ll,rr,p<<1,l,mid);
	int P=check(ll,rr,p<<1,l,mid);
	return P?P:check(ll,rr,p<<1|1,mid+1,r);
}
int get_0()
{
	if (C==9||C==10) return 1;
	int l=0,r=n-1;
	while (l<r)
	{
		int mid=(l+r)>>1;
		int p=query(0,mid);
		if (p) a[mid+1]=p,r=mid;
		else l=mid+1;
	}
	return l+1;
}
vector<int> perm(int N)
{
	for (int i=1;i<=n;i++) a[i]=b[i]=0;
	n=N;ans.clear();
	build();
	int l=get_0();int r=l;
	add(l);c[l]=0;
//	cout<<l<<endl;
	for (int i=l;i<n;i++) if (!a[i]) a[i]=query(0,i-1);
	for (int i=2;i<=l;i++) if (!b[i]) b[i]=query(i-1,n-1);
	b[1]=a[n]=n;
//	for (int i=1;i<=n;i++) cout<<a[i]<<" ";cout<<endl;
//	for (int i=1;i<=n;i++) cout<<b[i]<<" ";cout<<endl;
	reverse(b+1,b+n+1);
//	for (int i=1;i<=n;i++) cout<<b[i]<<" ";cout<<endl;
	for (int i=1;i<n;i++)
	{
		int x=lwb(a+1,a+n+1,i+1)-a;
//		cout<<i<<":"<<x;
		if (x>r)
		{
			c[x]=i,r=x,add(x);
//			cout<<endl;
			continue;
		}
		x=lwb(b+1,b+n+1,i+1)-b;x=n-x+1;
//		cout<<" "<<x;
		if (x<l)
		{
			c[x]=i,l=x,add(x);
//			cout<<endl;
			continue;
		}
		x=check(l,r);
//		cout<<" "<<x<<endl;
		c[x]=i,add(x);
	}
	for (int i=1;i<=n;i++) ans.pb(c[i]);
//	for (int x:ans) cout<<x<<" ";cout<<endl;
	return ans;
}
