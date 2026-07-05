#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

void init(int c, int t) {
	return;
}

vector<int> perm(int n) {
	vector<int> a(n, 0), p(n, -1);
	int pos = n - 1;
	for (int i = 0; i < n - 1; ++i) {
		a[i] = query(i + 1, n - 1);
		if (a[i] == 0) {
			pos = i;
			break;
		}
	}
	for (int i = pos + 1; i < n; ++i) {
		a[i] = query(0, i - 1);
	}
	vector<bool> q(n, 0);
	p[pos] = 0;
	q[0] = 1;
	for (int i = 0; i < pos; ++i) {
		if (i == 0 || a[i] != a[i - 1]) {
			p[i] = a[i];
			q[a[i]] = 1;
		}
	}
	for (int i = pos + 1; i < n; ++i) {
		if (i == n - 1 || a[i] != a[i + 1]) {
			p[i] = a[i];
			q[a[i]] = 1;
		}
	}
	int l = 0, r = n - 1, val = n - 1;
	while (1) {
		while (l < pos && p[l] != -1) {
			++l;
		}
		while (r > pos && p[r] != -1) {
			--r;
		}
		if (l == pos && r == pos) {
			break;
		}
		while (q[val]) {
			--val;
		}
		if (a[l] > a[r]) {
			p[l] = val;
			q[val] = 1;
			++l;
		} else {
			p[r] = val;
			q[val] = 1;
			--r;
		}
	}
	return p;
}
