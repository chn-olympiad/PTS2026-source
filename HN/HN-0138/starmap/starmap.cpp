#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
bool G[505][505];

void init(int c,int t){
    return;
}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	for(int i = 0;i <= n + 1;i++){
		for(int j = 0;j <= n + 1;j++){
			G[i][j] = 0;
		}
	}
	for(int i = 0;i < m;i++){
		G[u[i]][v[i]] = 1;
		G[v[i]][u[i]] = 1;
	}
	if(k == 2){
		report(n * (n - 1) / 2);
		for(int i = 1;i <= n;i++){
			for(int j = i + 1;j <= n;j++){
				if(G[i][j] == 0){
					invert(vector<int>{i,j});
				}
			}
		}
	}
}