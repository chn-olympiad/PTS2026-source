#include <iostream>
#include <vector>
#include <set>
#include "perm.h"
using namespace std;
int C;
void init(int c, int t) {
	C = c;
    return;
}
const int maxn = 3e4 + 10;
std::vector<int> perm(int n) {
	vector<int> a(n), vis(n);
	for (int i = 0; i < n; i++) a[i] = -1, vis[i] = 0;
	if (C >= 9 && C <= 10) {
		int lst = 0;
		for (int i = 0; i < n; i++) {
			int x = query(0, i);
			if (x != lst) {
				a[i] = lst; lst = x; vis[a[i]] = 1;
			}
		}
		for (int i = 0, j = 0; i < n; i++) {
			if (a[i] == -1) {
				while (vis[j]) j++;
				a[i] = j; j++;
			}
		}
		/*for (int i = 0; i < n; i++) {
			cout << a[i] << ' ';
		} cout << '\n';*/
		return a;
	}
	if (C >= 11 && C <= 12) {
		int l = 0, r = n - 1;
		while (l < r) {
			int mid = (l + r) >> 1;
			if (query(l, mid)) {
				r = mid;
			} else {
				l = mid + 1;
			}
		}
		a[l] = 0;
		int le = l - 1, ri = r + 1, cnt = 1;
		for (int i = 1; i < n; i++) {
			if (le == -1 || ri == n) break;
			if (query(le, ri - 1) == cnt + 1) {
				a[le] = cnt++; le--;
			} else {
				a[ri] = cnt++; ri++;
			}
		}
		while (le >= 0) a[le] = cnt++, le--;
		while (ri < n) a[ri] = cnt++, ri++;
		/*for (int i = 0; i < n; i++) {
			cout << a[i] << ' ';
		} cout << '\n';*/
		return a;
	}
	set<int> st;
	for (int i = 0; i < n; i++) st.insert(i);
	int l = 0, r = n - 1;
	while (l < r) {
		int mid = (l + r) >> 1;
		if (query(l, mid)) {
			r = mid;
		} else {
			l = mid + 1;
		}
	}
	a[l] = 0; vis[0] = 1; st.erase(l);
	int le = l, ri = l, cnt = 1;
	while (le != 0 && ri != n - 1) {
		// find out cnt l/r
		int op = query(0, ri);
		if (op > cnt) {
			// left
			int l = 1, r = le, x = op;
			while (l < r) {
				int mid = (l + r) >> 1, res = query(mid, ri);
				if (res > cnt) {
					l = mid + 1; x = res;
				} else {
					r = mid;
				}
			}
			l--; a[l] = cnt; // where cnt is
			vis[cnt] = 1; cnt++; st.erase(l);
			for (; cnt < x; cnt++) {
				int i = *(--st.upper_bound(ri));
				st.erase(i);
				a[i] = cnt; vis[cnt] = 1;
			}
			le = l;
		} else {
			// right
			int l = ri + 1, r = n - 1, x;
			while (l < r) {
				int mid = (l + r) >> 1, res = query(le, mid);
				if (res > cnt) {
					r = mid; x = res;
				} else {
					l = mid + 1;
				}
			}
			a[l] = cnt; // where cnt is
			if (l == n - 1) x = query(le, n - 1);
			vis[cnt] = 1; cnt++; st.erase(l);
			for (; cnt < x; cnt++) {
				int i = *st.lower_bound(le);
				st.erase(i); 
				a[i] = cnt; vis[cnt] = 1;
			}
			ri = l;
		}
	}
	if (le == 0) {
		int lst = cnt;
		for (int i = ri + 1; i < n; i++) {
			int x = query(0, i);
			if (x != lst) {
				a[i] = lst; lst = x; vis[a[i]] = 1;
			}
		}
		for (int i = 0, j = 0; i < n; i++) {
			if (a[i] == -1) {
				while (vis[j]) j++;
				a[i] = j; j++;
			}
		}
	}
	if (ri == n - 1) {
		int lst = cnt;
		for (int i = le - 1; i >= 0; i--) {
			int x = query(i, n - 1);
			if (x != lst) {
				a[i] = lst; lst = x; vis[a[i]] = 1;
			}
		}
		for (int i = n - 1, j = 0; i >= 0; i--) {
			if (a[i] == -1) {
				while (vis[j]) j++;
				a[i] = j; j++;
			}
		}
	}
	/*for (int i = 0; i < n; i++) {
		cout << a[i] << ' ';
	} cout << '\n';*/
	return a;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

1 4
6
4 2 3 5 0 1
6
4 0 3 2 5 1
6
4 5 3 0 2 1
6
3 2 0 1 5 4

9 3
6
0 4 1 3 2 5
6
0 1 2 3 5 4
6
0 4 2 1 3 5

11 3
6
5 3 1 0 2 4
6
5 4 3 2 1 0
6
0 1 2 3 4 5
*/
