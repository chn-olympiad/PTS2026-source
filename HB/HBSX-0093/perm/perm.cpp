#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	vector<int> p[n];
	int f,l=0,r=n-1;
	int tmp[30010];
	memset(tmp,0,sizeof(tmp));
	if(c==9||c==10){
		f=0;
	}
	else{
		while(l<r){
			int mid=(l+r)/2;
			if(query(l,mid)==0){
				l=mid;
			}
			else{
				r=mid;
			}
		}
		f=l;
	}
	for(int i=1;i<=n;i++){
		if(i==f){
			continue;
		}
		else{
			tmp[i]=query(i,f);
		}
	}
	for(int i=1;i<=n;i++){
		if(tmp[i]!=0){
			p[i]=(tmp[i+1]+i)%(n-1);
		}
	}
	for(int i=f;i<n;i++){
		p[i]=i;
	}
	for(int i=f;i>=0;i--){
		p[i]=f-i;
	}
	return p;
}
