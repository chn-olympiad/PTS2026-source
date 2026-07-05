#include <bits/stdc++.h>
#include "perm.h"
#define _rep(i,a,b) for(int i = a; i <= b; ++i)
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
using ll = long long; using pii = pair<int,int>;
int in(void) { int x; scanf("%d", &x); return x; }
void init(int c, int t) {
	return;
}
int fa[330000];
int find(int u) {
	while(fa[u] ^ u) u = fa[u] = fa[fa[u]];
	return u;
}
vector<int> perm(int n) {
	_rep(i,0,n + 1) fa[i] = i;
	vector<int> pre(n), suf(n), ans(n, -1);
	pre[n - 1] = n;
	int l = n - 2;
	while(~l && (pre[l] = query(0, l)) > 0) --l;
	int r = ++l;
	// debug("l = %d, r = %d\n", l, r);
	_rep(i,1,r) suf[i] = query(i, n - 1); suf[0] = n;
	ans[l] = 0, fa[l] = l + 1;
	_rep(i,1,n - 1) {
		if(pre[r] > i && suf[l] > i) {
			int id = find(l);
			fa[id] = id + 1, ans[id] = i;
		} else if(pre[r] > i) {
			while(suf[l] <= i) --l;
			fa[l] = l + 1, ans[l] = i;
		} else {
			while(pre[r] <= i) ++r;
			fa[r] = r + 1, ans[r] = i; 
		}
		// _rep(j,0,n - 1) debug("%d%c", ans[j], " \n"[j == n - 1]);
	}
	return ans;
}