#include<bits/stdc++.h>
#include "perm.h"

#define N 30005
#define pb push_back

int n,m,i,j,ans,k,w,p,v,cnt,lst,a[N],L[N],R[N];
int fn,flag;
std::vector<int>res;

void init(int c,int t){
	return;
}
int find1(int LL,int RR,int rp,int cnt){
	int mid,cc,res=-1;
	while(LL<=RR){
		mid=(LL+RR)>>1,cc=query(mid,rp);
		if(cc!=cnt) res=mid,lst=cc,LL=mid+1;
		else RR=mid-1;
	}
	return res;
}
int find2(int LL,int RR,int lp,int cnt){
	int mid,cc,res=-1;
	while(LL<=RR){
		mid=(LL+RR)>>1,cc=query(lp,mid);
		if(cc!=cnt) res=mid,lst=cc,RR=mid-1;
		else LL=mid+1;
	}
	return res;
}
int find(int LL,int RR){
	int mid,cc,res;
	while(LL<=RR){
		mid=(LL+RR)>>1,cc=query(0,mid);
		if(cc) res=mid,RR=mid-1;
		else LL=mid+1;
	}
	return res;
}
std::set<int>s;
std::vector<int> perm(int n){
	res.clear(),s.clear();
	for(i=0;i<n;i++) s.insert(i);
	std::set<int>::iterator it;
	for(i=0;i<n;i++) a[i]=-1,L[i]=-1,R[i]=-1; 
	int l,r;
	w=find(0,n-1),s.erase(w);
	l=w,r=w,a[w]=0,cnt=1,lst=1;
	for(;cnt<n;){		
		flag=0,fn=0;
		if(lst!=cnt){//[cnt,v-1]	
			it=s.lower_bound(l+2);
			a[*it]=cnt;
			cnt++;
			s.erase(*it);	
		}
		else{//binary search
			w=find1(0,l-1,r,cnt);
			if(w>=0) a[w]=cnt,cnt++,l=w;
			else{
				w=find2(r+1,n-1,l,cnt);
				a[w]=cnt,cnt++,r=w;
			}
			s.erase(w);
		}
	}
	for(i=0;i<n;i++) res.pb(a[i]);
	return res;
}
