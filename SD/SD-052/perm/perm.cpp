#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c1,t1,a[30005];
void init(int c,int t){ c1=c,t1=t; } 
vector<int> v;
map<pair<int,int>,int> ma;
int query1(int l,int r){
	if(ma.count({l,r})) return ma[{l,r}];
	return ma[{l,r}]=query(l,r);
}
vector<int> perm(int n){
	ma.clear(),v.clear();
	ma[{0,n-1}]=n;
	for(int i=0;i<n;i++) a[i]=-1;
	int k;
	if(query1(1,n-1)==0) k=0;
	else if(query1(0,n-2)==0) k=n-1;
	else{
		int l1=0,r1=n-1,mid;
		while(l1<=r1){
			mid=(l1+r1)>>1;
			if(query1(0,mid)>0) r1=mid-1,k=mid;
			else l1=mid+1;
		}
	}
	a[k]=0;
	int l=k,r=k,x=0,y;
	while(l>0||r<n-1){
		y=x,x=(l==r?1:query1(l,r));
		for(int k=l+1,i=y+1;i<=x-1;i++){
			while(a[k]!=-1) k++;
			a[k]=i;
		}
		if(0<l&&query1(0,r)!=x){
			int l1=0,r1=l-1,mid,k=0;
			while(l1<=r1){
				mid=(l1+r1)>>1;
				if(query1(mid,r)>x) l1=mid+1,k=mid;
				else r1=mid-1; 
			}
			a[k]=x,l=k;
		}
		else{
			int l1=r+1,r1=n-1,mid,k=n-1;
			while(l1<=r1){
				mid=(l1+r1)>>1;
				if(query1(l,mid)>x) r1=mid-1,k=mid;
				else l1=mid+1;
			}
			a[k]=x,r=k;
		}
	}
	for(int k=0,i=x+1;i<n;i++){
		while(a[k]!=-1) k++;
		a[k]=i;
	}
	for(int i=0;i<n;i++) v.push_back(a[i]);
	return v;
} 
