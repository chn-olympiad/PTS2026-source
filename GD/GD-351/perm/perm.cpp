#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
using ll=long long;
int C,T;
int n;
int const maxn=30000;
void init(int c,int t){
	C=c,T=t;
}
int a[maxn+1];
int id[maxn+1];
map<int,int>mp[maxn+1];
queue<int>fr;
int zl,zr;
int getfind(int l,int r){
	if(mp[l].count(r)){
		return mp[l][r];
	}
	mp[l][r]=query(l,r);
	return mp[l][r];
}
vector<int>perm(int N){
	n=N;
	for(int i=0;i<n;i++){
		id[i]=-1;
		a[i]=-1;
		mp[i].clear();
	}
	while(!fr.empty()){
		fr.pop();
	}
	zl=zr=0;
	{
		int ret=getfind(((n-1)>>1)+1,n-1);
		if(ret==0){
			int l=0,r=(n-1)>>1;
			int bl=0;
			while(l<r){
				int mid=(l+r)>>1;
				int ret=getfind(bl,mid);
				if(ret==0){
					l=mid+1;
					bl=mid+1;
				}
				else{
					r=mid;
				}
			}
			id[0]=l;
			a[l]=0;
			zl=zr=l;
		}
		else{
			int l=((n-1)>>1)+1,r=n-1;
			int br=n-1;
			while(l<r){
				int mid=(l+r+1)>>1;
				int ret=getfind(mid,br);
				if(ret==0){
					r=mid-1;
					br=mid-1;
				}
				else{
					l=mid;
				}
			}
			id[0]=l;
			a[l]=0;
			zl=zr=l;
		}
	}
	for(int p=1;p<n;p++){
		int ret=getfind(zl,zr);
		if(ret>p){
			id[p]=fr.front();
			fr.pop();
			a[id[p]]=p;
			continue;
		}
		ret=getfind(0,zr);
		if(ret>p){
			int al=0,ar=zl-1;
			while(al<ar){
				int mid=(al+ar+1)>>1;
				int ret=getfind(mid,zr);
				if(ret==p){
					ar=mid-1;
				}
				else{
					al=mid;
				}
			}
			id[p]=al;
			a[id[p]]=p;
			for(int i=al+1;i<zl;i++){
				fr.push(i);
			}
			zl=al;
			continue;
		}
		else{
			int al=zr+1,ar=n-1;
			while(al<ar){
				int mid=(al+ar)>>1;
				int ret=getfind(zl,mid);
				if(ret==p){
					al=mid+1;
				}
				else{
					ar=mid;
				}
			}
			id[p]=al;
			a[id[p]]=p;
			for(int i=zr+1;i<al;i++){
				fr.push(i);
			}
			zr=al;
			continue;
		}
	}
	vector<int>res;
	for(int i=0;i<n;i++){
		res.push_back(a[i]);
	}
	return res;
}
