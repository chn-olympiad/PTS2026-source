#include "perm.h"
#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define Rep(i,l,r) for(int i=l;i>=r;--i)
using namespace std;
int C;
void init(int c, int t) {
    C=c;
    return;
}
vector<int> perm(int n) {
    int pos=0,r=n-1,l;
    while(pos<r){
		int mid=(pos+r)>>1;
		if(query(0,mid)) r=mid;
		else pos=mid+1;
	}
	l=pos,r=pos;
	queue<int> lc;
	vector<int> ans(n);
	ans[pos]=0;
	int gl,dr;
	if(query(0,pos)==1) dr=1,gl=query(pos,n-1);
	else dr=0,gl=query(0,pos);
	int lst=1;
	while(l!=0||r!=(n-1)){
		if(dr){
			int nw=query(l,++r);
			if(nw>lst){
				ans[r]=lst;
				rep(i,lst+1,nw-1){
					ans[lc.front()]=i;
					lc.pop();
				}
				lst=nw;
			}
			else{
				lc.push(r);
			}
			if(nw>=gl){
				dr=1-dr;
				gl=query(0,r);
			}
		}
		else{
			int nw=query(--l,r);
			if(nw>lst){
				ans[l]=lst;
				rep(i,lst+1,nw-1){
					ans[lc.front()]=i;
					lc.pop();
				}
				lst=nw;
			}
			else{
				lc.push(l);
			}
			if(nw>=gl){
				dr=1-dr;
				gl=query(l,n-1);
			}
		}
	}
	rep(i,lst+1,n-1){
		ans[lc.front()]=i;
		lc.pop();
	}
	return ans;
}
