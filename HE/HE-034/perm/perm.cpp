
#include "perm.h"
#include <bits/stdc++.h> 
using namespace std;
int C;
void init(int c, int t) {
    C=c;
	return;
}
int ql[114514];
int qr[114514];
int pos[114514];
int a[114514];
int l,r;

std::vector<int> perm(int n) {
	for(int i=0;i<=n+5;i++){
		a[i]=-1;
		pos[i]=-1;
		ql[i]=-1;
		qr[i]=-1;
	}
	for(int i=n;i>=1;i--){
		ql[i]=query(0,i-1);
		if(ql[i]>0){
			pos[0]=i;
		}else{
			for(int j=1;j<=pos[0];j++){
				qr[j]=query(j-1,n-1);
			}
			break; 
		}
	}
	l=pos[0];r=pos[0];
	queue<int>q;
	while(!q.empty()){
		q.pop();
	}
	for(int i=1;i<n;i++){
		int flag;
		if(ql[r]>i&&qr[l]>i){
			if(q.empty()){
//				cout<<"WhatCanISay???";
			}
			pos[i]=q.front();
			q.pop();
			continue;
		}else if(ql[r]>i){
			flag=0;//Ïò×ó 
		}else{
			flag=1;//ÏòÓÒ 
		}
		if(flag==0){
			while(l>1){
				l--;
				if(qr[l]>i){
					pos[i]=l;
					break;
				}
				q.push(l);
			}
		}else{
			while(r<n){
				r++;
				if(ql[r]>i){
					pos[i]=r;
					break;
				}
				q.push(r);
			}
		}
	}

	
	for(int i=0;i<n;i++){
		if(pos[i]>=0){
			a[pos[i]]=i;
		}else{
//			cout<<"ManBaOut!!";
		}
	}
	vector<int> res;
    for(int i=1;i<=n;i++){
    	res.push_back(a[i]);
	}
	return res;
}
