#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=1e2+5;
int a[N],b[N][N],ll,rr;
bool v[N][N],v1[N];
int C,T,n;
std::vector<int> ans;
void init(int c, int t) {
	C=c,T=t;
	return;
}
int que(int x,int y){
	if(x>y||x<0||x>=n||y<0||y>=n) return -1;
	if(v[x][y]) return b[x][y];
	v[x][y]=1;
	return b[x][y]=query(x,y);
}
std::vector<int> perm(int t) {
	ans.clear();
	memset(v,0,sizeof v);
	memset(v1,0,sizeof v1);
	memset(b,0,sizeof b);
	memset(a,0,sizeof a);
	n=t;
	ll=rr=0;
	for(int i=0;i<n;i++){
		int l=0,r=n-1,nw=i+1;
//		cout<<ll<<" "<<rr<<" "<<que(ll,rr)<<endl;
		if(que(ll,rr)>=nw){
			for(int j=ll;j<=rr;j++){
				if(!v1[j]){
					a[j]=nw-1;
					v1[j]=1;
					break;
				}
			}
			continue;
		}
		if(que(0,rr)>nw) r=ll-1;
		if(que(ll,n-1)>nw) l=rr+1;
//		cout<<l<<" "<<r<<" "<<nw<<endl;
		while(l<r){
			int mid=(l+r)>>1;
			if(que(min(mid,ll),max(mid,rr))<nw){
				if(r<ll) r=mid-1;
				else l=mid+1;
			}else{
				if(r<ll) l=mid;
				else r=mid;
			}
		}
//		cout<<l<<" "<<r<<endl;
		a[r]=nw-1; v1[r]=1;
		if(nw==1) ll=rr=r;
		ll=min(ll,r); rr=max(rr,r);
	}
	for(int i=0;i<n;i++) ans.emplace_back(a[i]);
	return ans;
}