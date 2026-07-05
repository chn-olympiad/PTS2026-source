#include "perm.h"
#include <bits/stdc++.h>
int n,a[100005],v[100005],w[100005],q[100005],tot,c,t;
void init(int c, int t) {
    return;
}
int mx(int a,int b){
	return a>b?a:b;
}
int mn(int a,int b){
	return a<b?a:b;
}
std::vector<int> perm(int n){
	memset(v,0,sizeof(v));
	memset(w,0,sizeof(w));
	int st;
	for(int i=0;i<n;i++){
		if(query(i,i)!=0) st=i; 
	}
	v[st]=1;
	w[st]=0;
	for(int i=1;i<n;i++){
		for(int j=0;j<n;j++){
			int l=mn(j,st),r=mx(j,st);
			int s=query(l,r);
			if(s>=i){
				v[j]=1;
				w[j]=i;
				i=s;
				break;
			}
		}
	}
	std::vector<int>b;
	tot=0;
	for(int i=0;i<n;i++) if(!v[i]) q[++tot]=i;
	tot=0;
	for(int i=0;i<n;i++){
		if(v[i]) b.push_back(w[i]);
		else b.push_back(q[++tot]);
	}
	return b;
}
