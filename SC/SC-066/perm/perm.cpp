#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
	return;		
}
//int query(int l,int r){
//	cout<<l<<" "<<r<<endl;
//	int x;
//	cin>>x;
//	return x;
//}

int a[30100],l,r,mi;
int ji[30100],cnt,op;
void d(int xl,int xr){
	if(xl==xr){
		l=r=xl;
		a[xl]=0;
		return;
	}
	op=query(xl,(xl+xr)/2);
	if(op==0){
		d((xl+xr)/2+1,xr);
	}
	else
		d(xl,(xl+xr)/2);
}
bool pp=0;
void lc(int xl,int xr,int w){
//	cout<<"左侧"<<xl<<" "<<xr<<endl;
	if(xl==xr){
		a[xl]=w;
		//!
//		cout<<"为什么"<<l<<" "<<xl<<endl;
		op=query(xl,r);
		mi=max(mi,max(op-1,w));
		for(int i=xl+1;i<l;i++){
			ji[++cnt]=i;
//			cout<<"放进来"<<endl;
		}
		l=xl;
		return;
	}
	op=query((xl+xr+1)/2,r);
	pp=1;
	if(op>w+1){
		lc((xl+xr)/2+1,xr,w);
	}  
	else{
		lc(xl,(xl+xr)/2,w);
	}
}
void rc(int xl,int xr,int w){
//		cout<<"右侧"<<xl<<" "<<xr<<endl;
	if(xl==xr){
		a[xl]=w;
		//!
		op=query(l,xl);
		mi=max(mi,max(op-1,w));
		for(int i=r+1;i<xl;i++){
			ji[++cnt]=i;
		}
		r=xl;
		return;
	}
	op=query(l,(xl+xr+1)/2);
	pp=1;
	if(op>w+1){
		
		rc(xl,(xl+xr)/2,w);
	}  
	else{
		rc((xl+xr)/2+1,xr,w);
	}
}
std::vector<int> perm(int n) {
	cnt=0,mi=0;
	vector<int> q(n);
	for(int i=0;i<n;i++) a[i]=-1;
	//find(0)
	d(0,n-1);
	for(int i=1;i<n;i++){
		pp=0;
//		cout<<"我在查"<<i<<"  "<<l<<" "<<r<<" "<<mi<<endl;
		if(mi>=i){
			a[ji[cnt--]]=i;
			continue;
		}
		if(l!=0&&(r==n-1||query(0,r)>i)){
			lc(0,l-1,i);
		}
		else{
			rc(r+1,n-1,i);
		}
//		for(int j=0;j<n;j++) cout<<a[j]<<" ";
//		cout<<endl;
	}
//	for(int i=0;i<n;i++) cout<<a[i]<<" ";
//	cout<<endl;
	for(int i=0;i<n;i++) q[i]=a[i];
	return q;
}