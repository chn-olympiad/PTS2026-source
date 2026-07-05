//石丰源 SN-0032 陕西安康长兴综合高级中学 
#include "perm.h"
#include<bits/stdc++.h>
#define maxn int(3e4+10)
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int a[maxn],l,r,idl,idr,pre=0,prel=-1,prer=-1;
	bool flgl=0,flgr=0,vis[maxn];
	memset(vis,0,sizeof(vis));
	for(int i=1;i<=(n+1)/2;i++){
		if(!flgl){
			l=query(i,n-1);
			if(prel==l){flgl=1; idl=i-1;}
			if(prel!=l){a[i-1]=l; vis[l]=1; prel=l;}
		}
		if(!flgr){
			r=query(0,n-i-1);
			if(prer==r){flgr=1; idr=n-i;}
			if(prer!=r){a[n-i]=r; vis[r]=1; prer=r;}
		}
		if(flgl&&flgr) break;
	}	
	for(int i=idl;i<=idr;i++)
		for(int j=pre;j<n;j++)
			if(!vis[j]){
				a[i]=j; vis[j]=1; 
				pre=j; break;
			}
	vector<int> 
	return a;
}
