#include <bits/stdc++.h>
#include "perm.h"
#define rs resize
using namespace std;
void init(int c,int t){return;}
std::vector<int> perm(int n){
	vector<int> l,r,re,vs,a,b,h,lr,nt,pr,hm;
	l.rs(n),r.rs(n),re.rs(n),vs.rs(n),a.rs(n),b.rs(n),h.rs(n),lr.rs(n),nt.rs(n),pr.rs(n),hm.rs(n);
	for(int i=0;i<n;i++) l[i]=r[i]=re[i]=-1,vs[i]=lr[i]=0;
	int po=n-1;
	l[po]=n;
	po--;
	while(1){
		if(!po){
			l[po]=1;
			break;
		}
		l[po]=query(0,po);
		if(!l[po]){
			po++;
			break;
		}
		po--;
	}
	r[0]=n;
	for(int i=1;i<=po;i++) r[i]=query(i,n-1);
	int zz=n-1;
	re[po]=0;
	vs[0]=1;
	for(int i=0;i<po&&i+1<n;i++) if(r[i]!=r[i+1]) re[i]=r[i+1],vs[re[i]]=1;
	for(int i=max(1,po);i<n;i++) if(l[i]!=l[i-1]) re[i]=l[i-1],vs[re[i]]=1;
	for(int i=0;i<n;i++) if(!vs[i]) lr[i]=2;
	for(int i=po-1,ntt=po;i>=0;i--) if(re[i]!=-1) nt[i]=ntt,pr[ntt]=i,ntt=i;
	a[0]=0;
	h[n-1]=!vs[n-1];
	for(int i=n-2;i>=0;i--) h[i]=h[i+1]+(!vs[i]);
	for(int i=1;i<=po;i++) a[i]=a[i-1]+(re[i]==-1);
	for(int i=1;i<=po;i++) if(re[i]!=-1) b[i]=h[re[pr[i]]];
	hm[po]=b[po]-a[po];
	for(int i=pr[po];i>=1;i=pr[i]) hm[i]=min(hm[nt[i]],b[i]-a[i]);
	int nw=0,aa=0,bb=0;
	while(1){
		while(nw<po&&a[nw]-aa<=0) nw=nt[nw];
		while(bb-aa<hm[nw]){
			bb++;
			while(vs[zz]) zz--;
			vs[zz]=1;
		}
		while(a[nw]-aa>0){
			aa++,bb++;
			while(vs[zz]) zz--;
			lr[zz]=1;
			vs[zz]=1;
		}
		if(nw==po) break;
	}
	int ll=0,rr=n-1;
	for(int i=n-1;i>=0;i--){
		if(lr[i]==1){
			while(re[ll]!=-1) ll++;
			re[ll]=i;
		}
		if(lr[i]==2){
			while(re[rr]!=-1) rr--;
			re[rr]=i;
		}
	}
	return re;
}
