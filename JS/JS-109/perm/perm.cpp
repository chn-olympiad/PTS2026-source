// 只测试本试题目录 (should be ~/Desktop/day2/perm/) 下的 perm.cpp (not ~/Desktop/JS-xxx/)

#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int nine_or_ten;

void init(int c, int t) {
	if (c == 9 || c == 10) {
		nine_or_ten = 1;
	}
	return;
}

int L[30005], R[30005];
set<int> st;

vector<int> perm(int n) {
	vector<int> a(n);
	for (int i = 0; i < n; i++) {
		st.insert(i);
		a[i] = -1;
	}
	int l = 0, r = n - 1;
	if (nine_or_ten) {
		r = 0;
	}
	while (l < r) {
		int mid = (l + r) / 2;
		if (query(0, mid)) {
			r = mid;
		} else {
			l = mid + 1;
		}
	}
	r = l;
	a[l] = 0;
	for (int i = 1; i < n; ) {
		if (r < n - 1 && (l == 0 || query(l, n - 1) > i)) {
			while (r < n) {
				r++;
				int x = query(l, r);
				if (x > i) {
					a[r] = i;
					for (int j = i + 1; j < x; j++) {
						L[j] = l, R[j] = r;
					}
					i = x;
					break;
				}
			}
		} else {
			// cerr << l << "#" << r << " " << i << endl;
			while (l >= 0) {
				l--;
				int x = query(l, r);
				// cerr << l << " " << r << " " << x << endl;
				if (x > i) {
					a[l] = i;
					for (int j = i + 1; j < x; j++) {
						L[j] = l, R[j] = r;
					}
					i = x;
					break;
				}
			}
		}
	}
	set<int> can;
	for (int i = 0; i < n; i++) {
		if (a[i] != -1) {
			st.erase(a[i]);
		} else {
			can.insert(i);
		}
	}
	for (int x : st) {
		a[*can.lower_bound(L[x])] = x;
		can.erase(can.lower_bound(L[x]));
	}
	return a;
}