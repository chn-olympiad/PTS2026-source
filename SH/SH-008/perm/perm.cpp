#include<bits/stdc++.h>
#include"perm.h"

int cid,T,a[30005];
bool b[30005];

void init(int c,int t){
	cid=c;T=t;
}

std::vector<int>perm(int n){
	std::vector<int>V;int cr=n-1;
	for(int i=n-2;i>=0;i--){
		a[i+1]=query(0,i);
		if(a[i+1]==0)break;
		cr=i;
	}
	a[cr]=0;
	for(int i=0;i<cr;i++)a[i]=query(i+1,n-1);
	for(int i=0;i<n;i++)V.push_back(0);
	for(int i=0;i<cr;i++){
		if(i==0||(a[i-1]!=a[i])){
			V[i]=a[i];b[a[i]]=1;
		}
	}
	for(int i=n-1;i>cr;i--){
		if(i==n-1||(a[i+1]!=a[i])){
			V[i]=a[i];b[a[i]]=1;
		}
	}
	int l=0,r=n-1,cnt=n-1;
	while(l<cr||r>cr){
		if(r==cr||(l<cr&&a[l]>a[r])){
			int rem=a[l++];
			while(l<cr&&a[l]==rem){
				while(b[cnt])cnt--;
				b[cnt]=1;V[l++]=cnt;
			}
		}
		else{
			int rem=a[r--];
			while(r>cr&&a[r]==rem){
				while(b[cnt])cnt--;
				b[cnt]=1;V[r--]=cnt;
			}
		}
	}
	for(int i=0;i<n;i++){
		a[i]=0;b[i]=0;
	}
	return V;
}
