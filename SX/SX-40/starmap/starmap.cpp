#include "starmap.h"
#include<bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}

vector<int> st, as;

int ans = 0;
int mp[510][510];
unordered_map<int, bool> vis;

void dfs(int p, int mxp, int k, int sum, int n){
	if(sum > ans){
		ans = sum; as = st;
	}
	if(p > n*(n-1)/2) return ;
	for(int s = st.size() ? st[st.size() - 1] + 1 : 0; s < (1 << n); s ++) if(!vis[s] && __builtin_popcount(s) == k){
		vis[s] = 1;
		st.push_back(s);
		for(int i = 1; i <= n; i ++) if(s & (1 << (i - 1))){
			for(int j = 1; j <= n; j ++) if(i != j && (s & (1 << j - 1))){
				sum -= mp[i][j];
				sum += (mp[i][j] ^= 1);
			}
		}
		dfs(p + 1, mxp, k, sum, n);
		for(int i = 1; i <= n; i ++) if(s & (1 << (i - 1))){
			for(int j = 1; j <= n; j ++) if(i != j && (s & (1 << j - 1))){
				sum -= mp[i][j];
				sum += (mp[i][j] ^= 1);
			}
		}
		vis[s] = 0;
		st.pop_back();
	}
} 

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	ans = 0;
	memset(mp, 0, sizeof mp);
	int sum = 0;
	for(int i = 0; i < u.size(); i ++){
		int x = u[i], y = v[i];
		mp[x][y] = mp[y][x] = 1;
		sum += 2;
	}
	dfs(1, p, k, sum, n);
	report(ans >> 1);
	for(auto s : as){
		vector<int> vv;
		for(int i = 1; i <= n; i ++) if(s & (1 << i - 1)){
			vv.push_back(i);
		}
		invert(vv);
	}
}