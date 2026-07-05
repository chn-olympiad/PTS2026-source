#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int calc(int n, int l, int r, vector<int> p) {
	int ret = 0;
	vector<int> f(n + 1);
	for (int i = l; i <= r; ++i) {
		f[p[i]] = 1;
	}
	while (f[ret]) {
		++ret;
	}
	return ret;
}

void init(int c, int t) {
	return;
}

vector<int> perm(int n) {
	vector<int> p(n, -1);
	if (n <= 10) {
		vector<vector<int>> a(n, vector<int>(n));
		iota(p.begin(), p.end(), 0);
		for (int i = 0; i < n; ++i) {
			for (int j = i; j < n; ++j) {
				a[i][j] = query(i, j);
			}
		}
		do {
			int flag = 1;
			for (int i = 0; i < n; ++i) {
				if (flag) {
					for (int j = i; j < n; ++j) {
						if (calc(n, i, j, p) != a[i][j]) {
							flag = 0;
							break;
						}
					}
				}
			}
			if (flag) {
				return p;
			}
		} while (next_permutation(p.begin(), p.end()));
	} else {
		vector<int> f(n + 1);
		f[p[0] = 0] = 1;
		for (int i = 1, l = 1; i < n; ++i) {
			int t = query(0, i);
			if (t != l) {
				f[p[i] = l] = 1;
			}
			l = t;
		}
		for (int i = 0, x = 0; i < n; ++i) {
			while (f[x]) {
				++x;
			}
			if (p[i] == -1) {
				f[p[i] = x] = 1;
			}
		}
		return p;
	}
}