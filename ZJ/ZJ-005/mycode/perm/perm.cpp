#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
namespace {
	const int N = 1e6 + 10;
	vector<int> ans;
	bool vis[N];
	int cur;
};
void init(int c, int t) { return; }
inline void upd(int u, int v) {
	ans[u] = v, vis[v] = 1;
	while (cur >= 0 && vis[cur]) --cur;
}
inline void solve(int l, int r, int c, int type) {
	if (l == r) {
		upd(l, 0);
		return;
	}
	int e = !type ? query(l, r - 1) : query(l + 1, r);
	// cerr << "find solve:" << l << ' ' << r << ' ' << c << ' ' << type << ' ' << e << endl;
	if (e < c) {
		if (!type) upd(r, e);
		else upd(l, e);
		if (!type) solve(l + 1, r, ans[r], !type);
		else solve(l, r - 1, ans[l], !type);
	} else { 
		if (!type) upd(r, vis[e] ? cur : e);
		else upd(l, vis[e] ? cur : e);
		if (!type) solve(l, r - 1, c, type);
		else solve(l + 1, r, c, type);
	}
}
vector<int> perm(int n) {
	ans.resize(n), cur = n - 1;
	for (int i = 0; i <= cur; i++) vis[i] = 0;
	for (int &v : ans) v = -1;
	upd(0, query(1, n - 1));
	solve(0, n - 1, ans[0], 0);
	// for (int v : ans) cerr << v << ' ';
	// cerr << endl;
	return ans;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -fsanitize=undefined,address