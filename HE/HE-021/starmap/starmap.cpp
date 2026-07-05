#include "starmap.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}

int flag, ans, a[510];
bool vis[510][510];

bool Solve(int n, int k){
	int sum = 0;
	for(int i = 1;i < k;i++){
		for(int j = i + 1;j <= k;j++){
			if(vis[a[i]][a[j]]){
				sum++;
			}
		}
	}
	
	if(sum >= k * (k - 1) / 2 - sum) return 0;
	ans += (k * (k - 1) / 2 - 2 * sum);
	for(int i = 1;i < k;i++){
		for(int j = i + 1;j <= k;j++){
			vis[a[i]][a[j]] = !vis[a[i]][a[j]], vis[a[j]][a[i]] = !vis[a[j]][a[i]];
		}
	}
	return 1;
}

void dfs(int x, int num, int k, int n){
	if(x == n + 1){
		if(num == k){
			if(Solve(n, k)) flag = 1;
		}
		return;
	}
	if(num < k){
		a[num + 1] = x;
		dfs(x + 1, num + 1, k, n);
	}
	dfs(x + 1, num, k, n);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	ans = m;
	for(int i = 1;i <= n;i++){
		for(int j = 1;j <= n;j++){
			if(i == j) vis[i][j] = 1;
			else vis[i][j] = 0;
		}
	}
	for(int i = 0;i < m;i++){
		vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
	}
    while(1){
    	flag = 0;
    	dfs(1, 0, k, n);
    	if(!flag) break;
	}
	report(ans);
}
