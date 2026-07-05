#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
void init(int c,int t){
	return;
}
vector<int>a,d;
stack<int>b;
int c[100010];
int get0(int l,int r){
	if(l==r)return l;
	int mid=(l+r)/2;
	int u=query(l,mid);
	if(u)return get0(l,mid);
	else return get0(mid+1,r);
}
vector<int>perm(int n){
	a.clear(),d.clear();
	for(int i=1;i<=n;i++)a.push_back(0);
	for(int i=0;i<n;i++)c[i]=0;
	int l,r,p0;
	int u=n,x=u;
	for(int i=1;i<n;i++){
		int t=query(i,n-1);
		if(t!=x)a[i-1]=t,c[t]=i-1,d.push_back(t),x=t;
		if(t==0){
			p0=i-1;
			break;
		}
	}
	u=n,x=u;
	for(int i=n-2;i>=p0;i--){
		int t=query(0,i);
		if(t!=x)a[i+1]=t,c[t]=i+1,d.push_back(t),x=t;
		if(t==0)break;
	}
	l=r=p0;
	sort(d.begin(),d.end());
	d.push_back(n);
	for(int i=0;i+1<d.size();i++){
		if(c[d[i]]<l){
			for(int j=c[d[i]]+1;j<l;j++)b.push(j);
			for(int j=d[i]+1;j<d[i+1];j++)a[b.top()]=j,b.pop();
			l=c[d[i]];
		}else{
			for(int j=r+1;j<c[d[i]];j++)b.push(j);
			for(int j=d[i]+1;j<d[i+1];j++)a[b.top()]=j,b.pop();
			r=c[d[i]];
		}
//		cout<<d[i]<<' '<<c[d[i]]<<' '<<l<<' '<<r<<endl;
	}
	if(d.size()){
		for(int j=d[d.size()-1]+1;j<n;j++){
			a[b.top()]=j;
		}
	}
//	for(int i=0;i<n;i++)cout<<a[i]<<' ';
//	cout<<endl;
	return a;
}
//cd desktop\day2\perm
//g++ grader.cpp perm.cpp -o perm -std=c++14 -O2 -static
//perm.exe
