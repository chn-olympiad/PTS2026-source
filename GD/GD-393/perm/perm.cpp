#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=3e4+5;
int emp[maxn],tt=0; 
bool rig(int x,int l,int r,int n){return l==0||query(l,n-1)!=x;}
int srch(int x,int pl,int pr,bool dir,int n){//lf/rt
	if(dir&&pr==n-2) return n-1;
	if(!dir&&pl==1) return 0;
	int l=1,r=(dir?n-1-pr:pl);
	while(l<r){
		int mid=(l+r)>>1,ql=pl,qr=pr;
		(dir?qr=pr+mid:ql=pl-mid);
		if(query(ql,qr)==x) l=mid+1;
		else r=mid;
	}
	return (dir?pr+r:pl-r);
}
vector<int> perm(int n) {
	vector<int> ans(n);
    int l=0,r=-1,res=0;tt=0;
	while(res<n){
		int Pos=srch(res,l,r,rig(res,l,r,n),n),nxt,o;
		ans[Pos]=res;
		if(res==0){l=r=Pos;res++;continue;}
		if(Pos<l){
			nxt=query(Pos,r),o=Pos+1;
			for(int i=res+1;i<nxt;i++) ans[tt?emp[tt--]:o++]=i;
			while(o<l) emp[++tt]=o++; 
			l=Pos;
		}
		else{
			nxt=query(l,Pos),o=Pos-1;
			for(int i=res+1;i<nxt;i++) ans[tt?emp[tt--]:o--]=i;
			while(o>r) emp[++tt]=o--;
			r=Pos;
		}
		res=nxt;
	}
	return ans;
}
void init(int c, int t) {
    return;
}
