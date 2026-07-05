#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=110;
int C,T,n;
int a[N],p[N];
void init(int c,int t){C=c;T=t;return;}
//~ int query(int l,int r){
	//~ memset(p,0,sizeof(p));
	//~ for(int i=l;i<=r;i++){p[a[i]]=true;}
	//~ for(int i=0;i<=n;i++) {if(!p[i]) return i;}
	//~ return -1;
//~ }
int search(int l,int r,int mex){
	int ql=0,qr=l,res=-1;
	while(ql<=qr){
		int mid=(ql+qr)/2;
		if(query(mid,r)!=mex){ql=mid+1;res=mid;}
		else qr=mid-1;
	}if(res!=-1) return res;
	ql=r+1,qr=n,res=-1;
	while(ql<=qr){
		int mid=(ql+qr)/2;
		if(query(l,mid)!=mex){qr=mid-1;res=mid;}
		else ql=mid+1;
	}
	return res;
}
set<int> s,t;
vector<int> perm(int n){
	vector<int> b(n);
	for(int i=0;i<n;i++) cin>>a[i];
	if(9<=C&&C<=10){
		//~ solve1();
		int lst=1,mex=1;
		b[0]=0;
		for(int i=1;i<n;i++){
			if((mex=query(0,i))!=lst){
				b[i]=lst;
				for(int j=lst+1;j<mex;j++){
					auto it=s.begin();auto vt=*it;
					b[vt]=j;
					s.erase(it);
				}
				lst=mex;
			}
			else s.insert(i);
		}
		return b;
	}
	int l=0,r=n-1,mex=1,pos;while(l<r){
		int mid=(l+r)/2;
		if(query(l,mid)!=0) r=mid;
		else l=mid+1;
	}
	if(11<=C&&C<=12){
		//~ solve2();
		b[l]=0;
		while(mex!=n){
			if(query(l-1,r)==mex+1){l--;b[l]=mex++;}
			else {r++;b[r]=mex++;}
		}
		return b;
	}
	b[l]=0;int lst=0;
	
	while(mex!=n){
		pos=search(l,r,mex);
		b[pos]=lst;
		lst=mex;
		mex=query(min(pos,l),max(pos,r));
		//~ printf("Mex=%d\n",mex);
		if(pos<l){
			for(int i=pos;i<l;i++){
				s.insert(i);
			}
			for(int i=lst;i<mex;i++){
				auto it=s.begin();auto vt=*it;
				b[vt]=i;
				s.erase(it);
			}
		}else if(pos>r){
			for(int i=r+1;i<=pos;i++){
				s.insert(i);
			}
			for(int i=lst;i<mex;i++){
				auto it=s.end();auto vt=*(--it);
				b[vt]=i;
				s.erase(it);
			}
		}
		if(pos<l) l=pos;else r=pos;
	}
	return b;
}
