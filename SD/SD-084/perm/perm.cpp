#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 110;
int cc, ttt;
int n, p[N];
int ans[N];
int q[N][N];
void init(int c, int t){
	cc = c;
	ttt = t;
}
bool tt[N];
std::vector<int> perm(int n){
	memset(ans, -1, sizeof(ans)); 
	memset(tt, 0, sizeof tt);
	vector<int> res;
	for(int l = 0; l <= n-1; l++){
		for(int r = l + 1; r <= n-1; r++){
			q[l][r] = query(l, r);
		}
	}
	for(int l = 0; l <= n - 1; l++){
		for(int r = l+1; r <= n-1; r++){
			if(q[l][r] != q[l][r-1] && r != l + 1){
				ans[r] = q[l][r-1];
				tt[q[l][r-1]] = 1;
			} 
		}
	}
	for(int l = 0; l <= n - 1; l++){
		for(int r = l+1; r <= n-1; r++){
			if(l && q[l][r] != q[l-1][r]){
				ans[l - 1] = q[l][r];
				tt[q[l][r]] = 1;
			} 
		}
	}
	for(int i = 0; i < n; i++){
		if(ans[i] >= 0) continue;
		if(ans[i] == -1){
			for(int j = 0; j < n; j++){
				if(tt[j] == 0){
					ans[i] = j;
					tt[j] = 1;
					break;
				} 
			}
		}
	}
	for(int i = 0; i < n; i++) res.push_back(ans[i]);
	return res;
}
/*
不会打交互QwQ 
*/
