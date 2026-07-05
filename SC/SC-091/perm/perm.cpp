#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
#define mid (l+r>>1)
const int N=3e4+12;
int C,T,p0,lb,rb,now,f,st[N],tp,a[N],temp[N];
void init(int c, int t) {
	C=c;T=t;
    return;
}
std::vector<int> perm(int n) {
	tp=0;
	p0=0;
	int l=0,r=n-1;
	if(C==9||C==10)p0=0;
	else while(l<=r)
	{
		if(query(0,mid)>0)p0=mid,r=mid-1;
		else l=mid+1;
	}
	a[p0]=0;
	//
	lb=rb=p0;
	now=1;
	while(lb>0||rb<n-1)
	{
		if(lb==0)f=1;
		else if(rb==n-1)f=0;
		else if(query(0,rb)>now)f=0;
		else f=1;
		//
		if(f==0)
		{
			int x=lb-1,tmp;
			while((tmp=query(x,rb))==now)st[++tp]=x--;
			a[x]=now;
			rep(i,now+1,tmp-1)a[st[tp--]]=i;
			now=tmp;
			lb=x;
		}
		else 
		{
			int x=rb+1,tmp;
			while((tmp=query(lb,x))==now)st[++tp]=x++;
			a[x]=now;
			rep(i,now+1,tmp-1)a[st[tp--]]=i;
			now=tmp;
			rb=x;
		}
		
	}
	vector<int>res;
	rep(i,0,n-1)res.push_back(a[i]);
	return res;
}