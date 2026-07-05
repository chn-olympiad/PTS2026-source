#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

void init(int c, int t) {
	return;
}

vector<int> perm(int n) {
	vector<int> a(n, 0), b(n, 0), p(n, -1);
	a[n - 1] = n;
	b[0] = n;
	int pos = 0;
	for (int i = n - 2; i >= 0; --i) {
		a[i] = query(0, i);
		if (a[i] == 0) {
			pos = i + 1;
			break;
		}
	}
	p[pos] = 0;
	for (int i = pos; i > 0; --i) {
		b[i] = query(i, n - 1);
	}
	
	return p;
}
