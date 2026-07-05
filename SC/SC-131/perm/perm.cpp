#include<bits/stdc++.h>
#include "perm.h"
const int N = 1e2 + 10;
std::vector<int> ans;
int cc, q[N][N], p[N];
bool vis[N];
void init(int c, int t) {
	cc = c;
	return;
}
std::vector<int> perm(int n) {
	ans.resize(n, -1);
	for(int i = 0; i < n; i++){
		p[i] = i;
	}
	for(int i = 0; i < n; i++){
		for(int j = i; j < n; j++){
			q[i][j] = query(i, j);
		}
	}
//	if(cc == 9 || cc == 10){
//		
//	}else{
	do{
		bool flg = true;
		for(int i = 0; i < n; i++){
			for(int j = i; j < n; j++){
				for(int k = 0; k <= n; k++){
					vis[k] = false;
				}
				for(int k = i; k <= j; k++){
					vis[p[k]] = true;
				}
				int val = 0;
				for(int k = 0; k <= n; k++){
					if(!vis[k]){
						val = k;
						break;
					}
				}
				if(val != q[i][j]){
					flg = false;
					break;
				}
			}
			if(!flg) break;
		}
		if(flg){
			for(int i = 0; i < n; i++){
				ans[i] = p[i];
			}
			break;
		}
	}while(std::next_permutation(p, p + n));
//	}
	return ans;
}