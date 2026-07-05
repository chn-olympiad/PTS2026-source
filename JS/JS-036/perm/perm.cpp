#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

int c, t;

void init(int _c, int _t) {
	c = _c, t = _t;
}

vector<int> perm(int n) {
	int lq = 0, rq = n - 1;
	int lf = query(1, n - 1), rf = query(0, n - 2);
	vector<int> v(n, -1);
	v[lq] = lf, v[rq] = rf;
	while (lq < rq - 1) {
		if (lf < rf) {
			int c = query(0, rq - 2);
			rq--;
			if (c < rf) v[rq] = rf = c;
		} else {
			int c = query(lq + 2, n - 1);
			lq++;
			if (c < lf) v[lq] = lf = c;
		}
	}
	set<int> uno;
	for (int i = 0; i < n; i++) uno.insert(i);
	for (int x: v) if (~x) uno.erase(x);
	int lu = 0, ru = n - 1;
	lf = rf = n;
	while (true) {
		while (~v[lu] and lu <= lq) lf = min(lf, v[lu]), lu++;
		while (~v[ru] and ru >= rq) rf = min(rf, v[ru]), ru--;
		if (lu > lq and ru < rq) break;
		int t = *uno.rbegin();
		if (lu > lq) v[ru] = t;
		else if (ru < rq) v[lu] = t;
		else if (lf > rf) v[lu] = t;
		else v[ru] = t;
		uno.erase(--uno.end());
	}
	return v;
}