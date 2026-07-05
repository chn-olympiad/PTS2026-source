#include "starmap.h"
#include <bits/stdc++.h>
const int N = 500 + 5;
using namespace std;
void init(int c, int t) {
    return;
}
int g[N][N];
void print(int n){
	for(int i=1;i<=n;i++){
	
		for(int j=1;j<=n;j++){
			cerr<<g[i][j]<<" \n"[j==n];
		}
	}
	cerr<<'\n';
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			g[i][j] = 0;
		}
	}
	if(k == 3){
		for(int i=0;i<m;i++){
			g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
		}
		vector<vector<int> > op;
		for(int i=1;i<=n;i++){
			for(int j=i + 1;j<=n;j++){
				for(int k=j + 1;k<=n;k++){
					int x = g[i][j] + g[i][k] + g[j][k];
					if(x <= 1){
						g[j][i] = g[i][j] ^= 1;
						g[k][i] = g[i][k] ^= 1;
						g[k][j] = g[j][k] ^= 1;
						op.push_back({i,j,k});
//						print(n);
					}
				}
			}
		}
		int res = 0;
		for(int i=1;i<=n;i++){
		
			for(int j=i + 1;j<=n;j++){
				res += g[i][j];
			}
		}		
//		cerr<<"!!! "<<res<<'\n';
		report(res);
		if(op.size() <= p){
			for(vector<int> v : op){
//				cerr<<v[0]<<" "<<v[1]<<" "<<v[2]<<'\n';
				invert(v);
			}
		}

	}else{
		report(n * (n - 1) / 2);
	}
	
}
/*
0 1
5 1 3 500
2 1
*/
