#include "starmap.h"
#include <bits/stdc++.h>

// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

void init(int c, int t) {
    return;
}

const int maxn = 25;

int ulib[maxn], vlib[maxn];
int edge[maxn][maxn];

std::vector<int> chosen;

int initstate;
int ans = 0;
std::vector<int> ofnow;
std::vector<int> toans;

int n;

int popcount(int x) {
	int res = 0;
	while (x) {
		res += 1;
		x -= x & (-x);
	} return res;
}

int staterize(int state, int chose) {
	for (int i = 0; i < n * (n - 1) / 2; i++) {
		int u = ulib[i], v = vlib[i];
		if (chose >> u - 1 & 1)
			if (chose >> v - 1 & 1)
				state ^= 1 << i;
	} return state;
}

int dfsed, maxdfs = 200000;

std::mt19937 generator(19911225);

void dfs(int state, int step) {
	std::shuffle(chosen.begin(), chosen.end(), generator);
	
	if (dfsed > maxdfs) return;
	dfsed += 1;
	
	int np = popcount(state);
	if (ans < np) {
		ans = np;
		toans = ofnow;
	}
	
	if (step == 0) return;
	
	for (auto i : chosen) {
		ofnow.push_back(i);
		dfs(staterize(state, i), step - 1);
		ofnow.pop_back();
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    	::n = n;
		for (int i = 1, k = 0; i <= n; i++)
			for (int j = i + 1; j <= n; j++, k++) {
				ulib[k] = i;
				vlib[k] = j;
				edge[i][j] = edge[j][i] = k;
			}	
	
		initstate = 0;
		for (int i = 0; i < m; i++)
			initstate |= 1 << (edge[u[i]][v[i]]);
		
		chosen.clear();
	
		ans = popcount(initstate);
		
		for (int i = 0; i < 1 << n; i++)
			if (popcount(i) == k) 
				chosen.push_back(i);
				
		ofnow.clear();
		toans.clear();
		dfsed = 0;
		dfs(initstate, p);
		report(ans);
		
		for (auto i : toans) {
			std::vector<int> shouldinv;
			for (int j = 0; j < n; j++)
				if (i >> j & 1)
					shouldinv.push_back(j + 1);
			invert(shouldinv);
		}
}
