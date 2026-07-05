#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30010;
int C,T,a[N],pos[N],pre[N],suf[N];
void init(int c,int t){C=c,T=t;return;}
vector<int>ans;
set<int>st;
set<int>::iterator it;
void Clear(){
	st.clear(),ans.clear();
	memset(pos,0,sizeof(pos));
	memset(pre,0,sizeof(pre));
	memset(suf,0,sizeof(suf));
}
int get(int l,int r){
	int tmp;
	it=st.lower_bound(l);
	tmp=*it,st.erase(it);
	return tmp;
}
vector<int> perm(int n){
	Clear();
	int zpos=n-2;
	pre[n-1]=n;
	for(;zpos>=0;zpos--){
		pre[zpos]=query(0,zpos);
		if(pre[zpos]==0) break;
	}
	zpos++,pos[0]=zpos,suf[0]=n;
	for(int i=1;i<=zpos;i++) suf[i]=query(i,n-1);
	int l=zpos,r=zpos,x=zpos,y=zpos;
	for(int i=0;i<n;i++)
	  if(i!=zpos) st.insert(i);
	for(int i=1;i<n;i++){
		while(l>=0&&suf[l]<=i) l--;
		while(r<n&&pre[r]<=i) r++;
		int l1,r1,l2,r2;
		if(r>y) l1=r1=r;
		else l1=0,r1=y;
		if(l<x) l2=r2=l;
		else l2=x,r2=n-1;
		pos[i]=get(max(l1,l2),min(r1,r2));
		x=min(x,pos[i]),y=max(y,pos[i]);
	}
	for(int i=0;i<n;i++) a[pos[i]]=i;
	for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}
/*
remember to remove the file!

grader.cpp -o perm -std=c++14 -O2 -static
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/
