#include <bits/stdc++.h>
#include "perm.h"
using namespace std; 
int optt;
void init(int c, int t) {
	optt=c;
    return;
}
struct nodee{
	int l,r,val;
}qqqq[1000001];
bool cmpp(nodee x,nodee y){
	return x.r==y.r?x.l<y.l:x.r<y.r;
}
int ffa[1000001];
int ffind(int x){
	return x==ffa[x]?x:ffa[x]=ffind(ffa[x]);
}
std::vector<int> perm(int n) {
	vector<int>a;
	vector<int>b,ans;
	int vis[100001],idx=0;
	a.resize(100000);
	ans.resize(n);
	b.resize(100000);
	int las=0,nex=-1;
	for(int i=0;i<n;i++){
		a[i]=0;
	}
	for(int i=n-1;i>=0;i--){
		if(i!=n-1){
			a[i]=query(0,i);
			if(a[i]==0){
				idx=i+1;
				break;
			}
		}else a[i]=n;
	}
	for(int i=0;i<n;i++){
		while(las<a[i]){
			qqqq[las].val=las;
			qqqq[las].r=i;
			qqqq[las].l=nex+1;
			nex=-1;
			las++;
		}
		nex=i;
	}
	if(optt<=8||optt>=11){
		las=0;nex=n+1;
		for(int i=n-1;i>=0;i--){
			if(i!=0){
				if(i<=idx)b[i]=query(i,n-1);
				else b[i]=0;
			}
			else b[i]=n;
			while(las<b[i]){
				qqqq[las].val=las;
				qqqq[las].l=max(qqqq[las].l,i);
				qqqq[las].r=min(qqqq[las].r,nex-1);
				las++;
				nex=n;
	//			nxt=i;
			}
			nex=i;
			vis[i]=1;
			ffa[i]=i;
		}	
	}else{
		las=0;nex=n+1;
		for(int i=n-1;i>=0;i--){
			if(i!=0)b[i]=0;
			else b[i]=n;
			while(las<b[i]){
				qqqq[las].val=las;
				qqqq[las].l=max(qqqq[las].l,i);
				qqqq[las].r=min(qqqq[las].r,nex-1);
				las++;
				nex=n;
	//			nxt=i;
			}
			nex=i;
			vis[i]=1;
			ffa[i]=i;
		}	
	}
	sort(qqqq,qqqq+n,cmpp);
	for(int i=0;i<n;i++){
		int id=0;
		if(vis[ffind(qqqq[i].l)]){
			ans[ffind(qqqq[i].l)]=qqqq[i].val;
			id=ffind(qqqq[i].l);
			vis[id]=0;
		}else{
			ans[ffind(qqqq[i].l)+1]=qqqq[i].val;
			id=ffind(qqqq[i].l)+1;
			vis[id]=0;
		}
		if(id!=0&&!vis[id-1]){
			ffa[ffind(id-1)]=ffa[id];
		}
		if(id!=n-1&&!vis[id+1]){
			ffa[id]=ffind(id+1); 
		}
	}
	return ans;
}