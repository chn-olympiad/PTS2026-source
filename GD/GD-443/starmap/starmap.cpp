#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 509;
bool f[N][N];
bool chk(int i, int j, int k){
	if(f[i][j] && !f[j][k] && !f[i][k])
		return true;
	if(!f[i][j] && f[j][k] && !f[i][k])
		return true;
	if(!f[i][j] && !f[j][k] && f[i][k])
		return true;
	return false;
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	if(k == 3){
		memset(f, false, sizeof(f));
		vector<vector<int>> ans; 
		for(int i = 0; i < m; i++){
			f[u[i]][v[i]] = true;
		}
		int cnt = 0;
		for(int i = 1; i <= n-2; i++){
			for(int j = i+1; j <= n-1; j++){
				for(int k = j+1; k <= n; k++){
					if(!f[i][j] && !f[j][k] && !f[i][k]){
						f[i][j] = f[j][k] = f[i][k] = true;
						m += 3;
						cnt++;
						ans.push_back(vector<int>{i, j, k});
					}
				}
			}
		}
		for(int i = 1; i <= n-2; i++){
			for(int j = i+1; j <= n-1; j++){
				for(int k = j+1; k <= n; k++){
					if(chk(i, j, k)){
						f[i][j] = !f[i][j];
						f[i][k] = !f[i][k];
						f[j][k] = !f[j][k];
						m += 1;
						cnt++;
						ans.push_back(vector<int>{i, j, k});
					}
				}
			}
		}
		report(m);
		for(int i = 0; i < cnt; i++){
			invert(ans[i]);
		}
	}else{
    	report(n*(n-1)/2);
	}
}
