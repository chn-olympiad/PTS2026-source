#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30005;
void init(int c,int t){
	
}
int fa[N];
int find(int x){
	return fa[x]==x?x:fa[x]=find(fa[x]);
}
int L[N],R[N];
vector<int>perm(int n){
	vector<int>a(n);
	for(int i=0;i<=n;i++)fa[i]=i;
	fill(L,L+n,0),fill(R,R+n,0);
	L[n-1]=R[0]=n;
	int pos=n-2;// the pos of 0
	for(;~pos;--pos){
		L[pos]=query(0,pos);
		if(!L[pos])break;
	}
	++pos;
	for(int i=1;i<=pos;i++)R[i]=query(i,n-1);
	int l=pos,r=pos;
	fa[pos]=pos+1;
//	cout<<pos<<endl;
//	cout<<"kkk"<<endl;
	for(int x=1;x<n;x++){
		if(L[r]>x and R[l]>x){
			int t=find(l);
			a[t]=x;
			fa[t]=find(t+1);
			continue;
		}
		if(L[r]>x){
			while(R[l]<=x)--l;
			a[l]=x;
			fa[l]=find(l+1);
			continue;
		}
		if(R[l]>x){
			while(L[r]<=x)++r;
			a[r]=x;
			fa[r]=find(r+1);
			continue;
		}
//		assert(0);
	}
//	for(int e:a)cout<<e<<' ';
//	cout<<'\n';
	return a;
}
