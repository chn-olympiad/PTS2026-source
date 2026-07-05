#include "perm.h"
#include <vector>
#include <iostream>
using namespace std;
const int N = 3e4+5;
int cc,tt,nn,p[N],th[N],le[N],nowl,nowr;

int fdl(int val,int ll,int rr) {
	if(ll>rr || ll<0 || rr>=nn) return -1;
	int l = ll,r = rr,mid,ans = -1;
	while(l <= r) {
		mid = l+((r-l)>>1);
		//cout<<l<<", "<<r<<endl;
		if(query(mid,rr) > val) ans = mid, l = mid+1;
		else r = mid-1;
	}
	return ans;
}

int fdr(int val,int ll,int rr) {
	if(ll>rr || ll<0 || rr>=nn) return -1;
	int l = ll,r = rr,mid,ans = -1;
	while(l <= r) {
		//cout<<l<<", "<<r<<endl;
		mid = l+((r-l)>>1);
		if(query(ll,mid) > val) ans = mid, r=mid-1;
		else l=mid+1;
	}
	return ans;
}

void init(int c,int t) {
    cc = c,tt = t;
    return;
}

std::vector<int> perm(int n) {
	nn=n;
	int x = 0;
	for(int i=0;i<=n-1;i++) p[i]=-1,le[i]=1;
	for(int i=nowl;i<=nowr;i++) th[i]=1;
	std::vector<int> ans;
	for(int i=0; i<=n-1; i++) {
		int res = query(i, i);
		if(res != 0) { x = i; nowl=nowr=i; p[i] = 0; break; }
	}

	int y1=fdl(1,0,x),y2=fdr(1,x,n-1);
	int y=std::max(y1, y2);
    nowl = min(x, y), nowr = max(x, y);
    p[y]=1;
    th[0]=th[1]=1;

    int nval=2,nowv=2;
    while(nval<n) {
    	int tx=query(nowl,nowr);
    	//cout<<"range "<<nowl<<", "<<nowr<<endl;
    	//cout<<"handled "<<nval<<", "<<tx<<endl;
    	if(th[le[tx]]&&le[tx]>=nowl&&le[tx]<=nowr&&tx<nval) {
    		//cout<<"del "<<tx<<endl;
		    th[p[le[tx]]]=0, p[le[tx]]=-1; le[tx]=0; nval=min(nval,tx);
		    y1=fdl(nval,0,nowr),y2=fdr(nval,nowl,n-1);
            y=std::max(y1, y2);
            nowl = min(nowl, y), nowr = max(nowr, y);
            if(p[y]) th[p[y]]=0,le[p[y]]=0,p[y]=-1;
            p[y]=nval;
            le[p[y]]=y;
            th[nval]=1;
		} else if(tx>nval) {
            int pp=nval;
            for(int i=nowl;i<=nowr;i++) {
               if(p[i]==-1) {
               	    while(th[pp]||pp==tx) pp++;
               	    //cout<<i<<" -> "<<pp<<endl;
               	    p[i]=pp,le[pp]=i;
					//cout<<pp<<" -> "<<i<<endl;
					th[p[i]]=1;
			   }
			}
            nval=tx;
            //cout<<nval<<" -> for "<<tx<<endl;
		} else if(tx==nval) {
            y1=fdl(nval,0,nowr),y2=fdr(nval,nowl,n-1);
            y=std::max(y1, y2);
            //cout<<nval<<" find "<<y<<endl;
            nowl = min(nowl, y), nowr = max(nowr, y);
            nval++;
            while(th[nval-1]) nval++;
            //cout<<y<<" -> "<<nval-1<<endl;
            p[y]=nval-1;
            le[p[y]]=y;
            th[nval-1]=1;
            //cout<<nval<<" -> for "<<tx<<endl;
		}
	}

	for(int i=0;i<=n-1;i++) ans.push_back(p[i]);
    return ans;
}