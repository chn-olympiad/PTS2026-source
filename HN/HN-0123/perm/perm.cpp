#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
int Case;
void init(int c,int t){Case=c;}
const int N=3e4+5;
int t[N];
int n;
void up(int x,int v){x++;while(x<=n)t[x]+=v,x+=(x&-x);}
int qy(int x){x++;int s=0;while(x)s+=t[x],x-=(x&-x);return s;}
map<pair<int,int>,int>mp;
int get(int l,int r){
	if(!mp.count({l,r}))return mp[{l,r}]=query(l,r);
	return mp[{l,r}];
}
vector<int>perm(int _n){
	memset(t,0,sizeof t);
	mp.clear();
	n=_n;
	vector<int>p(n,-1);
	for(int i=0;i<n;i++)up(i,1);
	int L=n-1,R=0;
	{
		// find p_l=0
		int l=0,r=n-1;
		while(l<r){
			int d=(l+r)>>1;
			if(!get(0,d))l=d+1;
			else r=d;
		}
		p[l]=0;
		up(l,-1);
		L=R=l;
	}
	int ctr=1;
	for(int i=1;i<n;i++){
		if(!ctr)ctr=get(L,R);
		if(ctr>i){
			// i is in L+1~R-1
			int l=L+1,r=R-1;
			while(l<r){
				int d=(l+r)>>1;
				if(qy(d)-qy(L))r=d;
				else l=d+1;
			}
			// p_l is empty
			p[l]=i;
			up(l,-1);
			continue;
		}
		ctr=0;
		if(get(0,R)>i){
			// i is in 0~L-1
			int l=0,r=L-1;
			while(l<r){
				int d=(l+r+1)>>1;
				if(get(d,R)>i)l=d;
				else r=d-1;
			}
			p[l]=i;
			L=l;
			up(l,-1);
			continue;
		}
		// i is in R+1~n-1
		int l=R+1,r=n-1;
		while(l<r){
			int d=(l+r)>>1;
			if(get(L,d)>i)r=d;
			else l=d+1;
		}
		p[l]=i;
		R=l;
		up(l,-1);
	}
	return p;
}