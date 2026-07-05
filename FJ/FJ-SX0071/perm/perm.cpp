#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int w[30005], f[30005], g[30005];

void init(int c, int t) {
	return;
}

std::vector<int> perm(int n) {
	int L, R;
	for (int i = 0; i < n; i++) w[i] = -1, g[i] = f[i] = 0;
	w[0] = n - 1;
	for (int i = n - 2; i >= 0; i--)
		if ((f[i] = query(0, i)) > 0) w[0] = i;
		else break;
	L = R = w[0];
	vector<int> ans(n, -1);
	ans[L] = 0;
	for (int i = 1; i <= w[0]; i++) g[i] = query(i, n - 1);
	g[0] = f[n - 1] = n;
	for (int i = 1; i < n; i++) if (f[i] != f[i - 1]) ans[i] = f[i - 1];
	for (int i = 0; i < n - 1; i++) if (g[i] != g[i + 1]) ans[i] = g[i + 1];
	for (int i = 0; i < n; i++) if (ans[i] != -1) w[ans[i]] = i;
	set<int> qwq;
	for (int i = 0; i < n; i++) if (ans[i] == -1) qwq. insert(i);
	for (int i = 1; i < n; i++) {
		if (w[i] != -1) L = min(L, w[i]), R = max(R, w[i]);
		else {
			auto it = qwq. upper_bound(L);
			ans[*it] = i;
			L = min(L, *it), R = max(R, *it);
			qwq. erase(it);
		}
	}
	return ans;
}
//What a person mustn't do is learning OI.
