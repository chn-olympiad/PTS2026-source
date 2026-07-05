#include "perm.h"
#include<bits/stdc++.h>
#define P(i,s,t) for(register int i=s;i<=t;++i)
#define S(i,t,s) for(register int i=t;i>=s;--i)
using namespace std;

void init(int c,int t){return;}
int check(int l,int r,int o,int oo){
	int mid,ans=0;
	if(oo<=l)
		while(l<=r){
			mid=(l+r)>>1;
			if(query(oo,mid)>o) ans=mid,r=mid-1;
			else l=mid+1;
		}
	else
		while(l<=r){
			mid=(l+r)>>1;
			if(query(mid,oo)>o) ans=mid,l=mid+1;
			else r=mid-1;
		}
	return ans;
}
vector<int> perm(int n) {
	int res,l,r,tmp;
	bool T=1;
	vector<int> p(n),a;
	if(query(0,0)){
		p[0]=0;
		int z=1;
		P(i,1,n-1){
			res=query(0,i);
			if(res>z){
				p[i]=z++;
				while(res>z)
					p[a.back()]=z++,a.pop_back();
			}else a.push_back(i);
		}
		return p;
	}
	
	l=r=check(1,n-1,0,0),p[l]=0;
	l--,r++;
	P(o,1,n-1){
		if(l<0) T=1;
		else if(r>=n) T=0;
		else{
			if(query(0,r-1)>o) T=0;
			else T=1;
		}
		if(T){
			tmp=check(r,n-1,o,0);
			P(i,r,tmp-1) a.push_back(i);
			p[tmp]=o++;
			res=query(l+1,tmp);
			while(o<res) p[a.back()]=o++,a.pop_back();
			o--;
			r=tmp+1;
		}else{
			tmp=check(0,l,o,n-1);
			P(i,tmp+1,l) a.push_back(i);
			p[tmp]=o++;
			res=query(tmp,r-1);
			while(o<res) p[a.back()]=o++,a.pop_back();
			o--;
			l=tmp-1;
		}
	}
    return p;
}
