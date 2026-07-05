#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;

int xhyc;
map<pair<int, int>, int> xhymp;

void init(int c, int t) {
    xhyc = c;
}

int myquery(int l, int r) {
	auto p = make_pair(l, r);
	if (xhymp.count(p)) return xhymp[p];
	return xhymp[p] = query(l, r);
}

int myfind(int n) {
	if (xhyc == 9 || xhyc == 10) return 0;
	int l = 0, r = n - 1;
	while (l < r) {
		int mid = ((l + r) >> 1);
		if (myquery(0, mid) > 0) {
			r = mid; 
		} else {
			l = mid + 1;
		}
	}
	return l;
}

int myfindl(int n, int r, int num) {
	int l = 0;
	while (l < r) {
		int mid = ((l + r + 1) >> 1);
		if (myquery(mid, n - 1) > num) {
			l = mid;
		} else {
			r = mid - 1;
		}
	}
	return l;
}

int myfindr(int n, int l, int num) {
	int r = n - 1;
	while (l < r) {
		int mid = ((l + r) >> 1);
		if (myquery(0, mid) > num) {
			r = mid;
		} else {
			l = mid + 1;
		}
	}
	return l;
}

std::vector<int> perm(int n) {
	xhymp.clear();
	vector<int> res = vector<int>(n);
	set<int> s;
	for (int i = 0; i < n; ++i) s.insert(i);
	int l = myfind(n), r = l;
	res[l] = 0;
	s.erase(l);
	for (int i = 1; i < n; ++i) {
		int pos;
		if (*s.lower_bound(l) < r && myquery(0, r) > i && myquery(l, n - 1) > i) {
			pos = *s.lower_bound(l);
		} else if (myquery(l, n - 1) > i) {
			pos = myfindr(n, r + 1, i);
			r = pos;
		} else {
			pos = myfindl(n, l - 1, i);
			l = pos;
		}
		res[pos] = i;
		s.erase(pos);
	}
	return res;
}

// 8:35 start
// 9:28 end
// 10:30 optimized
// 13:18 tried to optimize again
