#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t){
    return;
}
vector<int> perm(int n) {
	vector<int>a(n),vis(n);
	int l=0,r=n-1,L=a[l]=query(1,r),R=a[r]=query(l,n-2),now=n-1;
	vis[a[l]]=vis[a[r]]=1;
	l++;r--;
	while(l<=r){
		if(L>R){
			int c=query(l+1,n-1);
			if(c==L){
				while(vis[now])now--;
				vis[a[l++]=now]=1;
			}
			else vis[a[l++]=L=c]=1;
		}
		else{
			int c=query(0,r-1);
			if(c==R){
				while(vis[now])now--;
				vis[a[r--]=now]=1;
			}
			else vis[a[r--]=R=c]=1;
		}
	}
	return a;
}
