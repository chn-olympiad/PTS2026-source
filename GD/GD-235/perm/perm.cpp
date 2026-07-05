#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 3e4 + 7;

void init(int c, int t) {
	
}

set<int> s;

int find0(int n) {
	int l = 0, r = n - 1;
	while (l < r - 1) {
		int mid = (l + r) / 2;
		if (query(mid, r) > 0) {
			l = mid;
		} else {
			r = mid - 1;
		}
	}
	return (query(l, l) > 0 ? l : r);
}

int extend(int n, int l, int r, int v) {
	if (query(l, r) > v) return (*s.lower_bound(l));
	if (query(0, r) > v) {
		int lx = 0, rx = l - 1;
		while (lx < rx - 1) {
			int mid = (lx + rx) / 2;
			if (query(mid, r) > v) {
				lx = mid;
			} else {
				rx = mid - 1;
			}
		}
		return (query(rx, r) > v ? rx : lx);
	} else {
		int lx = r + 1, rx = n - 1;
		while (lx < rx - 1) {
			int mid = (lx + rx) / 2;
			if (query(l, mid) > v) {
				rx = mid;
			} else {
				lx = mid + 1;
			}
		}
		return (query(l, lx) > v ? lx : rx);
	}
}

vector<int> perm(int n) {
	vector<int> ans(n, -1); 
	int pos = find0(n); ans[pos] = 0;
	int l = pos, r = pos; s.clear();
	for (int i = 0; i < n; i ++) s.insert(i);
	s.erase(pos);
	for (int v = 1; v < n; v ++) {
		pos = extend(n, l, r, v);
		ans[pos] = v;
		l = min(l, pos);
		r = max(r, pos);
		s.erase(pos);
	}
	return ans;
}
