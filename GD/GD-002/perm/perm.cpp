#include "perm.h"
#include<bits/stdc++.h>
#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fd(i,l,r) for(int i=(l);i>=(r);--i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define pi pair<int,int>
#define eb emplace_back
#define vi vector<int>
#define fi first
#define se second
#define ll long long
using namespace std;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int lt=n,l=0;
	vi a(n),b(n);
	fo(i,0,n-1) a[i]=-1,b[i]=-1;
	while(lt)
	{
		l++;
		int cur=query(l,n-1);
		if(cur<lt) a[l-1]=cur;
		lt=cur;
	}
	int r=n-1;lt=n;
	while(r>=l)
	{
		r--;
		int cur=query(0,r);
		if(cur<lt) a[r+1]=cur;
		lt=cur;
	}
	fo(i,0,n-1) if(a[i]!=-1) b[a[i]]=i;
	l=b[0],r=b[0];
	vi V;
	fo(i,1,n-1)
	{
		if(b[i]!=-1)
		{
			while(r<b[i]) r++,V.eb(r);
			while(l>b[i]) l--,V.eb(l);
		}
		a[V.back()]=i;V.pop_back();
	}
	return a;
}
