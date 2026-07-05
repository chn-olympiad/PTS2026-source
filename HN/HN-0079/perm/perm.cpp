#include<bits/stdc++.h>
#define eps 1e-7
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
typedef long double LD;
typedef long long LL;
typedef unsigned long long ULL;
typedef pair<int,int> pii;
#define fi first
#define se second
#define MOD 998244353
#define MAXN 300005

#include "perm.h"
int C,T,n;
void init(int c,int t){
	C=c,T=t;
	return;
}
vector<int>workA(){
	vector<int>a(n);
	vector<bool>bl(n);
	for(int i=1;i<n;i++)bl[i]=1;
	int las=n,en=n-1;
	for(int i=n-1;i>=1;i--){
		int t=query(0,i-1);
		if(t<las){a[i]=t,bl[t]=0,las=t;}
		else{
			while(en&&!bl[en])en--;
			if(!en)exit(-1);
			a[i]=en,bl[en]=0;
		}
	}
	return a;
}
vector<int>workB(){
	vector<int>a(n,0);
	int l=0,r=n-1,mex=n;
	while(l<r){
		int x=query(l+1,r);
		a[l]=x,l++;
		mex--;
		while(mex!=x)a[r]=mex,mex--,r--;
	}
	return a;
}
vector<int>work(){
	vector<int>a(n,0);
	vector<bool>bl(n);
	for(int i=0;i<n;i++)bl[i]=1;
	int en=n-1;
	int l=0,r=n-1,mex=n;
	int lmx=query(l+1,r),rmx=query(l,r-1);
	while(l<r){
		if(lmx>rmx){//del l
			if(lmx==mex){//a[l]>mex
				while(en&&!bl[en])en--;
				// if(en<=mex)assert(0);
				a[l]=en,bl[en]=0;
				mex=lmx,l++;
			}else{//a[l]=lmx
				a[l]=lmx,bl[lmx]=0;
				mex=lmx,l++;
			}
			if(l!=r)lmx=query(l+1,r);
		}else{//del r
			if(rmx==mex){//a[r]>mex
				while(en&&!bl[en])en--;
				// if(en<=mex)assert(0);
				a[r]=en,bl[en]=0;
				mex=rmx,r--;
			}else{//a[r]=rmx
				a[r]=rmx,bl[rmx]=0;
				mex=rmx,r--;
			}
			if(l!=r)rmx=query(l,r-1);
		}
	}
	return a;
}
vector<int>perm(int N){
	n=N;
	// if(C==9||C==10)return workA();
	// if(C==11||C==12)return workB();
	return work();
}