#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int x,k,i,j;set<int>s;
void init(int c,int t){return;}
vector<int> perm(int n){
	vector<int> a(n,-1);
	s.clear();
	for(i=0;i<n;i++)s.insert(i);
	for(k=n,i=0;i<n-1;i++){
		x=query(i+1,n-1);
		if(x<k)k=x;else continue;
		a[i]=x;s.erase(x);
		if(!x)break;
	}
	if(i==n-1)a[i]=0;
	for(k=n,j=n-1;j>i;j--){
		x=query(0,j-1);
		if(x<k)k=x;else continue;
		a[j]=x;s.erase(x);
		if(!x)break;
	}
	for(k=n,j=0;j<i;j++){
		if(~a[j])k=min(k,a[j]);
		else{
			x=*s.lower_bound(k);
			a[j]=x;s.erase(x);
		}
	}
	for(k=n,j=n-1;j>i;j--){
		if(~a[j])k=min(k,a[j]);
		else{
			x=*s.lower_bound(k);
			a[j]=x;s.erase(x);
		}
	}
	return a;
}