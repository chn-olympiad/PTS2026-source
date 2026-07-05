#include "starmap.h"
#define eb emplace_back
typedef std::vector<int> vi;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vi u,vi v){
	bool vis[505][505];
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			vis[i][j]=0;
		}
	}
	for(int i=0;i<n;i++){
		vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
	}
	if(k==2){
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!vis[i][j]){
					vis[i][j]=1;
					vi tmp(2);
					tmp[0]=i,tmp[1]=j;
					invert(tmp);
				}
			}
		}
		report(n*(n-1)/2);
	}else{
		report(n*(n-1)/2);
	}
}
