#include"perm.h"
#include<bits/stdc++.h>
#define R(x) memset(x , 0 , sizeof(x))
using namespace std;

const int M = 30010;
int C , T;
void init(int c , int t){ C = c , T = t; }

int f[M] , g[M] , mn[M] , pos[M] , pn , val[M] , vn , vis[M];
vector<int> perm(int n){
	R(f) , R(g) , R(mn) , R(pos) , R(val) , R(vis) , pn = vn = 0;
	vector<int> ans(n , -1);
	if(n == 1) return vector<int>(1 , 0);
	f[n - 1] = g[0] = n;
	int u = n - 2;
	while(1){
		f[u] = query(0 , u);
		if(!f[u] || !u) break;
		--u;
	}
	if(!f[u]) ++u;
	for(int i = 1; i <= u; ++i) g[i] = query(i , n - 1);
	for(int i = 1; i < n; ++i){
		if(g[i - 1] != g[i]) ans[i - 1] = g[i] , vis[g[i]] = 1;
		if(f[i - 1] != f[i]) ans[i] = f[i - 1] , vis[f[i - 1]] = 1;
	}
	for(int i = 0; i < u; ++i) mn[i] = ~ans[i] ? ans[i] : mn[i - 1];
	for(int i = n - 1; i > u; --i) mn[i] = ~ans[i] ? ans[i] : mn[i + 1];
	for(int i = 0; i < n; ++i){
		if(!vis[i]) val[vn++] = i;
		if(!~ans[i]) pos[pn++] = i;
	}
	sort(pos , pos + pn , [](int x , int y){ return mn[x] < mn[y]; });
	for(int i = 0; i < pn; ++i) ans[pos[i]] = val[i];
	return ans;
}