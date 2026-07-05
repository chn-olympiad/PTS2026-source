#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c_,t_;
struct lnr{
	int l,r;
}nm[30009];
void init(int c,int t){
	c_=c,t_=t;
	return ;
}
//void erf()
std::vector<int> perm(int n){
	vector<int> a(n);
	bool f[300086];
	memset(f,0,sizeof f);
//	nm[0].l=nm[0].r=0;
//	for(int i=1;i<n;i++){
//		nm[i].l=0;
//  		nm[i].r=n-1;
//	}
//	int p;
//	for(int i=1;i<n;i++){
//		int x=query(0,i);
//		if(x>q){
//			int o=1;
//			while(x-o){
//				nm[x-o].r=min(nm[x-o].r,i);
//			}
//		}
//	}
	srand(time(0));
	for(int i=0;i<n;i++){
		int x=rand()%n;
		while(f[x]){
			x=rand()%n;
		}
		a[i]=x;
		f[x]=1;
	}
	return a;
}