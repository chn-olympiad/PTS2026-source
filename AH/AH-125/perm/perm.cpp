#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T,a[30005],mex,k1,k2,b[30005],fg,N,pt;
int sum=1;
vector<int> ans;
void init(int c, int t){
	C=c;T=t;
	return;
}
/*
void ask(int l,int r,int x){
	int mid=(l+r)/2;
	int lf=query(l,mid),rt=query(mid+1,r);
	if(rt==x){
		k1=l,k2=r;
		return;
	}
	else if(lf==x){
		fg=1;k1=l,k2=r;
		return;
	}
	if(lf>x){
		ask(l,mid,x);
	}
	else{
		ask(mid+1,r,x);
	}
}
void ask2(int l1,int r1,int l2,int r2,int x){
	if(l2==r2){
		a[l2]=x;b[x]=l2;
		return;
	}
	int mid=(l2+r2)/2;
	int h1=query(l1,mid);
	int h2=query(mid+1,r2);
	if(h1==x){
		ask2(l1,r1,mid+1,r2,x);
	}
	else{
		ask2(l1,r1,l2,mid,x);
	}
}
void ask3(int l1,int r1,int l2,int r2,int x){
	if(l2==r2){
		a[l2]=x;b[x]=l2;
		return;
	}
	int mid=(l1+r1)/2;
	int h1=query(l1,mid);
	int h2=query(mid+1,r2);
	if(h1==x){
		ask3(l1,mid,l2,r2,x);
	}
	else{
		ask3(mid+1,r1,l2,r2,x);
	}
}*/
void find(int x,int l,int r){
	int g=query(l,r);
	if(g!=x){
		sum=g-1;
		for(int i=l;i<=r;i++){
			if(a[i]==-1){
				g--;
				if(b[g]==1) return;
				a[i]=g;b[g]=1;
			}
		}
		return;
	}
	for(int i=l-1;i>=0;i--){
		if(query(i,r)!=x){
			k1=i;a[i]=x;b[x]=1;
			return;
		}
	}
	for(int i=r+1;i<N;i++){
		if(query(l,i)!=x){
			k2=i;a[i]=x;b[x]=1;
			return;
		}
	}
}
std::vector<int> perm(int n){
/*	ask(0,n-1,0);
	if(!fg) ask2(k1,(k1+k2)/2,(k1+k2)/2+1,k2,0);
	else{
		ask3(k1,(k1+k2)/2,(k1+k2)/2+1,k2,0);
	}*/
	N=n;
	memset(a,-1,sizeof(a));
	for(int i=0;i<n;i++){
		if(query(i,i)!=0){
			k1=k2=i;a[i]=0;b[0]=1;
			break;
		}
	} 
	while(sum<n){
		find(sum,k1,k2);
		sum++;
	} 
	for(int i=0;i<n;i++){
		if(a[i]==-1){
			while(b[pt]==1){
				pt++;
			}
			b[pt]=1;
			a[i]=pt;
		}
	}
	for(int i=0;i<n;i++) cout<<a[i]<<" ";
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}
