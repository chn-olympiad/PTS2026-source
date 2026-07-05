#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int ccx,tt,p,ct;
map<pair<int,int>,int>d;
vector<int>a;
void init(int c,int t){
	ccx=c,tt=t;
	return;
}
int qq(int u,int v){
	if(d.count({min(u,v),max(u,v)}))return d[{min(u,v),max(u,v)}];
	return d[{min(u,v),max(u,v)}]=query(min(u,v),max(u,v));
}queue<int>q;
std::vector<int> perm(int n){
	d.clear();a.clear();
	a.resize(n,-1);
	// for(int i=0;i<n;i++){
	// 	if(qq(i,i)==1){a[i]=0;p=i;break;}
	// }
	int l=p,r=p;
	int L=0,R=n-1,mid;
	if(ccx==9||ccx==10){l=r=0;a[0]=0;goto A;}
	while(L<=R){
		mid=(L+R)>>1;
		// cerr<<L<<' '<<R<<' '<<mid<<'\n';
		if(qq(mid,0)==0)L=mid+1;
		else R=mid-1;
	}a[L]=0;l=r=L;
	A:;
	for(int i=1;i<n;i++){
		if(qq(l,r)>i){
			int u=q.front();q.pop();
			a[u]=i;continue;
		}bool flg=false;
		L=0,R=l-1;
		while(L<=R){
			int mid=(L+R)>>1;
			if(qq(mid,r)!=i)L=mid+1;
			else R=mid-1;
		}
		// for(int j=l-1;j>=0;j--){
		// 	if(qq(j,r)!=i){
		// 		a[j]=i;
		// 		for(int k=j+1;k<l;k++)q.push(k);
		// 		flg=true;l=j;
		// 		break;
		// 	}
		// }
		if(R>=0){
			a[R]=i;
			for(int k=R+1;k<l;k++)q.push(k);
			flg=true;l=R;
			continue;
		}
		L=r+1,R=n-1;
		while(L<=R){
			int mid=(L+R)>>1;
			if(qq(l,mid)!=i)R=mid-1;
			else L=mid+1;
		}
		a[L]=i;
		for(int k=r+1;k<L;k++)q.push(k);
		r=L;
		// for(int j=r+1;j<n;j++){
		// 	if(qq(l,j)!=i){
		// 		a[j]=i;
		// 		for(int k=r+1;k<j;k++)q.push(k);
		// 		r=j;break;
		// 	}
		// }
	}//ct++;cerr<<ct<<'\n';
	//for(auto y:a)cerr<<y<<' ';
	return a;
}
