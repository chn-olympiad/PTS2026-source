#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 3e4+10;
bool vis[N];

void init(int c, int t) {
	return;
}

vector<int> perm(int n) {
	memset(vis, 0, sizeof vis);
	vector<int> ans(n);
	ans[0] = query(1, n - 1);
	vis[ans[0]] = true;
	int k = n - 1;
	for (int l = 2; l < n; ++l) {
		int t = query(l, n - 1);
		if (t != ans[l - 2]) {
			ans[l - 1] = t;
			vis[t] = true;
		} else {
			k = l - 1;
			break;
		}
	}
	for (int r = n - 2; r >= k; --r) {
		ans[r + 1] = query(0, r);
		vis[ans[r + 1]] = true;
	}
	for (int i = 0; i < n; ++i) {
		if (!vis[i]) {
			ans[k] = i;
			break;
		}
	}
	return ans;
}
