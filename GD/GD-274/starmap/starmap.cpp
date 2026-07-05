#include "starmap.h"
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
#include<queue>
using namespace std;
#define fi first
#define se second
int C, T;
void init(int c, int t) {
	C = c, T = t;
}
int e[510][510];
void solve(int n) {
	
}
void solve3(int n) {
		for(int i = 1; i < n; i++) {
			for(int j = 1; j < n; j++) {
				if(i == j) continue;
				if(!e[i][j]) {
    				invert(std::vector<int>{i, j, n});
    				e[i][j] ^= 1;
    				e[i][n] ^= 1;
    				e[j][i] ^= 1;
    				e[j][n] ^= 1;
    				e[n][i] ^= 1;
    				e[n][j] ^= 1;
				}
			}
		}
		for(int i = 1; i < n; i++) {
			for(int j = 1; j < n; j++) {
				if(i == j) continue;
				if((!e[n][i]) && (!e[n][j])) {
    				invert(std::vector<int>{i, j, n});
    				e[i][j] ^= 1;
    				e[i][n] ^= 1;
    				e[j][i] ^= 1;
    				e[j][n] ^= 1;
    				e[n][i] ^= 1;
    				e[n][j] ^= 1;
				}
			}
		}
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	if(k & 1) {
		for(int i = 0; i < m; i++) {
			e[u[i]][v[i]] = 1;
			e[v[i]][u[i]] = 1;
		}
		int sum = 0;
		for(int i = 1; i <= n; i++) {
			int xxx = 0;
			for(int j = 1; j <= n; j++) {
				if(i != j) xxx ^= (!e[i][j]);
			}
			sum += xxx;
		}
		report(n * (n - 1) / 2 - sum / 2);
		if(k == 3) solve3(n);
		for(int i = 1; i <= n; i++) {
			for(int j = 1; j <= n; j++) {
				e[i][j] = 0;
			}
		}
	}
	else {
		report(n * (n - 1) / 2);
	}
}
