#include<bits/stdc++.h>
#include "perm.h"

int cnt,a[30010],x[30010];
bool ap[30010],as[30010];
int xc,xl,xr,nl,nr,sx,xmid,S,Sum,ml,mr,xml,xmr,xms,xmt;
void init(int c, int t) {
    return;
}
inline int lfloc(int al,int ar,int ax){
	int axl=nl,axr=al,axmid,lc=40000;
	while(axl<=axr){
		axmid=(axl+axr)>>1;
		if(query(axmid,ar)<=ax)axr=axmid-1;
		else axl=axmid+1,lc=axmid;
	}
	return lc;
}
inline int riloc(int al,int ar,int ax){
	int axl=ar,axr=nr,axmid,lc=40000;
	while(axl<=axr){
		axmid=(axl+axr)>>1;
		if(query(al,axmid)<=ax)axl=axmid+1;
		else axr=axmid-1,lc=axmid;
	}
	return lc;
}
std::vector<int>ve;
std::vector<int> perm(int n) {
	ve.clear();
	nl=0;nr=n-1;
	a[nl]=query(nl+1,nr);
	a[nr]=query(nl,nr-1);
	ap[nl]=ap[nr]=1;
	as[a[nl]]=as[a[nr]]=1;
	xl=nl;xr=nr;
	while(xl<=xr){
		xmid=(xl+xr)>>1;
		if(query(nl,xmid)==0)xl=xmid+1;
		else xr=xmid-1,sx=xmid;
	}
	a[sx]=0;ap[sx]=1;Sum=1;
	as[a[sx]]=1;
	ml=mr=sx;
	while(Sum<n-1){
		xmt=lfloc(ml,mr,Sum);
		xms=1;
		if(xmt==40000){
			xmt=riloc(ml,mr,Sum);
		}
		if(xmt>mr)mr=xmt;
		else if(xmt<ml)ml=xmt;
		xms=query(ml,mr);
		if(ap[xmt]==0){
			a[xmt]=Sum;
			ap[xmt]=1;
			as[a[xmt]]=1;			
		}
		Sum=xms;
	}
	S=0;
	for(int i=0;i<n;i++){
		as[a[i]]=1;	
	}
	for(int j=0;j<n;j++){
		if(ap[j]==1)continue;
		while(as[S]==1)S++;
		a[j]=S;
		ap[j]=1;
		as[S]=1;
	}
	for(int i=0;i<n;i++){
		ve.emplace_back(a[i]);
	}
	return ve;
}
