#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 30000;

map<pair<int, int>, int> q_cache;
int a[N + 10]; queue<int> que;

int query(int l, int r);

int Query(int l, int r) {
	if (q_cache.count({l, r})) return q_cache[{l, r}];
	int res = query(l, r); q_cache[{l, r}] = res; return res;
}

void init(int c, int t) {
	return;
}

std::vector<int> perm(int n) {
	q_cache.clear(); 
	while (!que.empty()) que.pop();
	int l = 0, r = n - 2, res = n - 1;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (Query(0, mid) > 0) res = mid, r = mid - 1;
		else l = mid + 1;
	}
	a[res] = 0; int L = res, R = res;
	for (int i = 1; i < n; ++i) {
		if (Query(L, R) > i) {
			a[que.front()] = i; que.pop();
			continue;
		}
		if (Query(0, R) > i) {
			l = 1, r = L - 1, res = 0;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (Query(mid, R) > i) res = mid, l = mid + 1;
				else r = mid - 1;
			}
			a[res] = i;
			for (int j = res + 1; j < L; ++j) que.push(j);
			L = res;
		}
		else {
			l = R + 1, r = n - 2, res = n - 1;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (Query(L, mid) > i) res = mid, r = mid - 1;
				else l = mid + 1;
			}
			a[res] = i;
			for (int j = R + 1; j < res; ++j) que.push(j);
			R = res;
		}
	}
	vector<int> ans(n, 0);
	for (int i = 0; i < n; ++i) ans[i] = a[i];
	return ans;
}
