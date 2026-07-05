#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
bool usd[30009];
int qry,tt,cc;
int rte[30009];
void init(int c, int t){
	cc=c;
	tt=t;
	return;
}
vector<int> perm(int n){
	int l=0,r=n-1;
	for(int i=0;i<n;++i){
		usd[i]=0;
		rte[i]=0;
	}
	while(l!=r){
		int mid=(l+r)/2;
		if(query(l,mid))r=mid;
		else l=mid+1;
	}
	rte[l]=0;
	int cur=1;
	int lll=l-1,rrr=l+1;
	while(cur<n){
		if(l>0){
			qry=query(0,r);
			if(qry>cur){
				int ll=0,rr=l-1;
				int qry;
				while(ll!=rr){
					int mid=(ll+rr+1)/2;
					qry=query(mid,r);
					if(qry>cur)ll=mid;
					else rr=mid-1;
				}
				l=ll;
				rte[ll]=cur;
				++cur;
				usd[ll]=1;
				while(cur<qry){
					while(lll){
						if(usd[lll])lll--;
						else break;
					}
					while(rrr<n){
						if(usd[rrr])rrr++;
						else break;
					}
					if(lll>l){
						usd[lll]=1;
						rte[lll]=cur;
						cur++;
					}
					else{
						usd[rrr]=1;
						rte[rrr]=cur;
						cur++;
					}
				}
			}
			else{
				int ll=r+1,rr=n-1;
				while(ll!=rr){
					int mid=(ll+rr)/2;
					qry=query(l,mid);
					if(qry>cur)rr=mid;
					else ll=mid+1;
				}
				r=ll;
				rte[ll]=cur;
				++cur;
				usd[ll]=1;
				while(cur<qry){
					while(lll){
						if(usd[lll])lll--;
						else break;
					}
					while(rrr<n){
						if(usd[rrr])rrr++;
						else break;
					}
					if(lll>l){
						usd[lll]=1;
						rte[lll]=cur;
						cur++;
					}
					else{
						usd[rrr]=1;
						rte[rrr]=cur;
						cur++;
					}
				}
			}
		}
		else{
			int ll=r+1,rr=n-1;
				while(ll!=rr){
					int mid=(ll+rr)/2;
					qry=query(l,mid);
					if(qry>cur)rr=mid;
					else ll=mid+1;
				}
				r=ll;
				rte[ll]=cur;
				++cur;
				usd[ll]=1;
				while(cur<qry){
					while(lll){
						if(usd[lll])lll--;
						else break;
					}
					while(rrr<n){
						if(usd[rrr])rrr++;
						else break;
					}
					if(lll>l){
						usd[lll]=1;
						rte[lll]=cur;
						cur++;
					}
					else{
						usd[rrr]=1;
						rte[rrr]=cur;
						cur++;
					}
				}
		}
	}
	vector<int> rtee;
	for(int i=0;i<n;++i)rtee.push_back(rte[i]);
	return rtee;
}
