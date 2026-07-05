#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

inline int ef1(int l,int r,int R,int x){
	while(l<r){
		int mid=(l+r+1)/2;
		if(query(mid,R)>x){
			l=mid;
		}
		else{
			r=mid-1;
		}
	}
	return l;
}

inline int ef2(int l,int r,int L,int x){
	while(l<r){
		int mid=(l+r)/2;
		if(query(L,mid)>x){
			r=mid;
		}
		else{
			l=mid+1;
		}
	}
	return r;
}

std::vector<int> perm(int n){
	vector<int>q(n,-1);
	int x=ef1(0,n-1,n-1,0);
	q[x]=0;
	int l=x,r=x,lst=1;
	queue<int>qp;
	while(l>0||r<n-1){
		if(query(0,r)>lst){
			int ysy=ef1(0,l-1,r,lst);
			q[ysy]=lst;
			for(int i=ysy+1;i<=l-1;i++){
				qp.push(i);
			}
			l=ysy;
			lst=query(l,r);
			for(int i=q[ysy]+1;i<lst;i++){
				q[qp.front()]=i;
				qp.pop();
			}
		}
		else{
			int ysy=ef2(r+1,n-1,l,lst);
			q[ysy]=lst;
			for(int i=r+1;i<ysy;i++){
				qp.push(i);
			}
			r=ysy;
			lst=query(l,r);
			for(int i=q[ysy]+1;i<lst;i++){
				q[qp.front()]=i;
				qp.pop();
			}
		}
	}
	return q;
}
