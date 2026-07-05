#include<bits/stdc++.h>
#include "perm.h"
 
using namespace std;

void init(int c, int t) {
	return;
}

std::vector<int> perm(int n) {
	std::vector<int> ans(n, -1);
	int now = 0, Q;
	int l = 0, r = 0;
	if (now == 0) {
		int L = 0, R = n - 1;
		while (L <= R) {
			int mid = (L + R) >> 1;
			if (query(L, mid) == 0) {
				L = mid + 1;
			} else {
				now = mid;
				R = mid - 1;
			}
		}
		ans[now] = 0;
		l = now, r = now;
		Q = 1;
	}
	
	while (r - l + 1 != n) {
		int x = query(0, r);
		int id = now;
		if (x == Q) {
			int L = r + 1, R = n - 1;
			while (L <= R) {
				int mid = (L + R) >> 1;
				if (query(l, mid) == Q) {
					L = mid + 1;
				} else {
					id = mid;
					R = mid - 1;
				}
			}
			r = id;
		} else {
			int L = 0, R = l - 1;
			while (L <= R) {
				int mid = (L + R) >> 1;
				if (query(mid, r) == Q) {
					R = mid - 1;
				} else {
					id = mid;
					L = mid + 1;
				}
			}
			l = id;
		}
		ans[id] = Q;
		now = id;
		Q = query(l, r);
		int j = ans[now] + 1;
		for (int i = l + 1; j < Q && i < r; ++i) {
			if (ans[i] == -1) {
				ans[i] = j++;
			}
		}
	}
	std::vector<bool> vis(n);
	for (int i = 0; i < n; ++i) {
		if (ans[i] != -1) {
			vis[ans[i]] = true;
		}
	}
	int j = n - 1;
	for (int i = 0; i < n; ++i) {
		if (ans[i] == -1) {
			while (j >= 0 && vis[j]) {
				--j;
			}
			ans[i] = j;
			vis[j] = true;
		}
	}
	return ans;
}

void coder() {
	freopen("perm.in", "r", stdin);
	freopen("perm.out", "w", stdout);
}

