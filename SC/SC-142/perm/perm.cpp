#include <bits/stdc++.h>
#include "perm.h"
using namespace std; 
int b[15][15],c[15];
void init(int c, int t) {
	freopen("perm.in","r",stdin); 
    return;
}
std::vector<int> perm(int n) {
	freopen("perm.out","w",stdout);
	memset(b,0,sizeof(b));
	memset(c,0,sizeof(c));
    vector<int> a;
    for(int l=1;l<=n;l++){
    	for(int r=l;r<=n;r++){
    		b[l][r]=query(l,r);
		}
	}
	for(int l=1;l<=n;l++){
		for(int r=l+1;r<=n;r++){
			if(b[l][r]!=b[l][r-1]){
				c[r]=b[l][r-1];
			}
		}
	}
	for(int r=n;r>=1;r--){
		for(int l=r-1;l>=1;l--){
			if(b[l][r]!=b[l+1][r]){
				c[l]=b[l+1][r];
			}
		}
	}
	for(int i=1;i<=n;i++){
		if(c[i]!=0){
			a.push_back(c[i]);
			continue;
		}
		a.push_back(n-1);
	}
	return a;
}