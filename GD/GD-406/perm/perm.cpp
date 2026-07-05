#include "perm.h"
#include<bits/stdc++.h>
#define pir std::pair<int,int>
#define mkp std::make_pair
const int maxn=3e4+5;

int C;
void init(int c,int t){
	C=c;
	return;
}

int tot,ans[maxn*2];
std::map<pir,int>mp;
void Gets(int l,int r){
	if(!mp[mkp(l,r)]) mp[mkp(l,r)]=++tot,ans[tot]=query(l,r);
}

int f[maxn];
bool use[maxn];
std::vector<int>vt;
std::vector<int> perm(int n){
	for(int i=1;i<=tot;i++) ans[i]=0;
	tot=0;
	mp.clear(),vt.clear();
	for(int i=0;i<n;i++) use[i]=0;
	for(int i=0;i<n;i++) vt.push_back(0);
	if(C==11||C==12){
		int mi=n-1;
		for(int i=0;i<n-1;i++){
			Gets(i+1,n-1);
			vt[i]=ans[mp[mkp(i+1,n-1)]];
			if(!ans[mp[mkp(i+1,n-1)]]){
				mi=i; break;
			}
		}
		for(int i=n-1;i>mi;i--){
			Gets(0,i-1);
			vt[i]=ans[mp[mkp(0,i-1)]];
		}
		return vt;
	}
	int l=-1,r=n,mid;
	if(C==9||C==10) r=0;
	else{
		while(l+1<r){
			mid=(l+r)>>1;
			Gets(0,mid);
			if(!ans[mp[mkp(0,mid)]]) l=mid;
			else r=mid;
		}
	}
	vt[r]=0,use[0]=1; 
	int tim=0; f[++tim]=r;
	l=r; int nw=1,lo,hi,mid2;
	while(l>=0&&r<n){
		if(!l&&r==n-1) break;
		Gets(l,n-1);
		if(ans[mp[mkp(l,n-1)]]==nw){
			lo=-1,hi=l;
			while(lo+1<hi){
				mid2=(lo+hi)>>1;
				Gets(mid2,n-1);
				if(ans[mp[mkp(mid2,n-1)]]==nw) hi=mid2;
				else lo=mid2;
			}
			vt[lo]=nw,use[nw]=1,f[++tim]=lo;
			l=lo;
		}
		else{
			lo=r,hi=n;
			while(lo+1<hi){
				mid2=(lo+hi)>>1;
				Gets(0,mid2);
				if(ans[mp[mkp(0,mid2)]]==nw) lo=mid2;
				else hi=mid2;
			}
			vt[hi]=nw,use[nw]=1,f[++tim]=hi;
			r=hi;
		}
		Gets(l,r);
		nw=ans[mp[mkp(l,r)]];
	}
	l=f[1],r=f[2]; 
	if(l>r) std::swap(l,r);
	int id=0,okl=l+1,okr=r-1,tmp,lst;
	for(int i=3;i<=tim;i++){
		tmp=vt[f[i]],lst=vt[f[i-1]]+1;
		for(int j=okl;j<=okr;j++){
			while(lst<tmp&&use[lst]) lst++;
			if(lst<tmp) vt[j]=lst,use[lst]=1,lst++;
			else{
				while(use[id]) id++;
				vt[j]=id,use[id]=1;
			}
		}
		if(f[i]<l) okr=l-1,l=f[i],okl=l+1;
		else okl=r+1,r=f[i],okr=r-1;
	}
	for(int i=okl;i<=okr;i++){
		while(use[id]) id++;
		vt[i]=id,use[id]=1;
	}
	return vt;
}
