#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;
using ll = long long;

constexpr int N = 10;

vector<bool> ok;
map<vector<bool>, bool> vis; 
int n, m, k, p, ans;
int u[N], v[N]; 
vector<int> msk, out, mov;
void dfs(int stp, int now) {
	vis[ok] = true;
	if(stp == 0) {
		if(ans < now) {
			ans = now, out = mov;
		}
		return;
	} else {
		for(auto S : msk) {
			vector<int> tmp;
			for(int i = 0 ; i < n ; i ++) {
				if(S & (1 << i)) {tmp.push_back(i);}
			}
			for(auto i : tmp) {
				for(auto j : tmp) {
					if(i != j) {
						now -= ok[i * n + j];
						ok[i * n + j] = !ok[i * n + j];
						now += ok[i * n + j];
					}
				}
			}
			mov.push_back(S);
			if(!vis[ok]) {
				dfs(stp - 1, now);
			}
			mov.pop_back();
			for(auto i : tmp) {
				for(auto j : tmp) {
					if(i != j) {
						now -= ok[i * n + j];
						ok[i * n + j] = !ok[i * n + j];
						now += ok[i * n + j];
					}
				}
			}
		}
	}
	return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	ok.resize(n * n, false);
	vis.clear();
	msk.clear();
	mov.clear();
	out.clear();
	ans = 0;
	for(int S = 0 ; S < (1 << n) ; S ++) {
		if(__builtin_popcount(S) == k) {
			msk.push_back(S);
		}
	}
	for(int i = 1 ; i <= m ; i ++) {
		cin>>u[i];
		u[i] --;
	}
	for(int i = 1 ; i <= m ; i ++) {
		cin>>v[i];
		v[i] --;
		ok[u[i] * n + v[i]] = true;
	}
	dfs(p, m * 2);
	report(ans / 2);
	for(auto i : mov) {
		vector<int> tmp;
		for(int j = 0 ; j < n ; j ++) {
			if(i & (1 << j)) {tmp.push_back(j + 1);}
		}
		invert(tmp);
	}
	return;
}
void init(int c, int t) {
	
	return;
}
