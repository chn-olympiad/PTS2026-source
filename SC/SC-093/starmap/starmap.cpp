#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int maxn = 510;
int n , m , k , p , ans , stk[maxn] , top , cnt[maxn] , tot , limit , vis[maxn][maxn];
vector<int> g[maxn];
inline void init(int c , int t) {
	return ;
}
inline void dfs(int x , int sum) {
	if(x == limit + 1) return ; 
	int last = sum;
	for(int i = 1; i <= tot; ++i) {
		for(int j = 0; j < k; ++j) {
			for(int p = j + 1; p < k; ++p) {
				if(vis[g[i][j]][g[i][p]]) sum--;
				else sum++;
				vis[g[i][j]][g[i][p]] ^= 1;
			}
		}
		if(sum >= last) {
			stk[x] = i;
			if(sum > ans) {
				top = x;
				for(int i = 1; i <= x; ++i) cnt[i] = stk[i];
				ans = sum;
			}
			dfs(x + 1 , sum);
		}
		for(int j = 0; j < k; ++j) {
			for(int p = j + 1; p < k; ++p) {
				if(vis[g[i][j]][g[i][p]]) sum--;
				else sum++;
				vis[g[i][j]][g[i][p]] ^= 1;
			}
		}
	}
}
inline void starmap(int nn , int mm , int kk , int pp , vector<int> u , vector<int> v) {
	n = nn;
	m = mm;
	k = kk;
	p = pp;
	tot = 0;
	top = 0;
	memset(vis , 0 , sizeof vis);
	for(int i = 1; i <= m; ++i) vis[min(u[i - 1] , v[i - 1])][max(u[i - 1] , v[i - 1])] = 1;
	int jc = 1;
	for(int i = 1; i <= k; ++i) jc *= (n - i + 1);
	for(int i = 1; i <= k; ++i) jc /= i;
	limit = log(10000000.0) / log(jc * 1.0) + 1;
	for(int i = 0; i < (1 << n); ++i) {
		if(__builtin_popcount(i) == k) {
			tot++;
			for(int j = 0; j < n; ++j) if((1 << j) & i) g[tot].push_back(j + 1);
		}
	}
	dfs(1 , m);
	report(ans);
	for(int i = 1; i <= top; ++i) invert(g[stk[i]]);
}
/*
Fire Fly
March Seven
4 2 2 20
1 2
2 3
*/