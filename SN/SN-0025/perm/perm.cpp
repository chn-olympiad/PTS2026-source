#include <bits/stdc++.h>
#include "perm.h"
//#define int long long
using namespace std;
using ll = long long;

int C;

void init(int c, int t) {
	srand(time(0));
	C = c;
}

vector<int> bf(int n) {
	vector<int> res(n);
	set<int> rm;
	for (int i=0; i<n; ++i) rm.insert(i);
	
	int L = -1, R;
	
	if (C == 9 || C == 10) {
		L = 0; R = 0;
	} else {
		for (int i=(1<<14); i; i>>=1) {
			if (L + i < n - 1 && query(0, L + i) == 0) L += i;
		} ++L; R = L;
	}	
	
	
	
//	cerr<<"-> " << L << ' ' << R << '\n';
//	return res;
	 
	auto add = [&](int x, int v) {
		auto p = rm.lower_bound(x);
		res[*p] = v;
		rm.erase(p);
	};
	
	add(L, 0);
	int now = 0;
	
	auto check_ok = [&](int x, int fd) {
		add(x, ++now);
		while (now + 1 < fd) add(L, ++now);
	};
	
	auto left_find = [&](int fd) {
		int tl = L;
		for (--L; L>=0; L-=2) {
			int tmp = query(L, R);
			if (tmp == now + 1) continue;
			if (L == tl - 1) {
				check_ok(L, tmp);
				if (tmp >= fd) return;
			} else {
				int cmp = query(L+1, R);
				if (cmp != now + 1) ++L, tmp = cmp;
				check_ok(L, tmp);
				if (tmp >= fd) return;
			}
		}
		if (L == -1) {
			L = 0;
			int tmp = query(L, R);
			if (tmp != now + 1) check_ok(L, tmp);
		} else if (L == -2) L = 0;
	};
	
	auto right_find = [&](int fd) {
		int tr = R;
		for (++R; R<n; R+=2) {
			int tmp = query(L, R);
			if (tmp == now + 1) continue;
			if (R == tr + 1) {
				check_ok(R, tmp);
				if (tmp >= fd) return;
			} else {
				int cmp = query(L, R-1);
				if (cmp != now + 1) --R, tmp = cmp;
				check_ok(R, tmp);
				if (tmp >= fd) return;
			}
		}
		
		if (R == n) {
			R = n - 1;
			int tmp = query(L, R);
			if (tmp != now + 1) check_ok(R, tmp);
		} else if (R == n + 1) R = n - 1;
	};
	unsigned int tag = 0;
	
	auto case1 = [&]() {
		int fd = query(0, R);
		if (fd != now + 1) {
			left_find(fd);
			if (now < n - 1) right_find(now + 2);
		} else right_find(now + 2), ++tag;
	};
	
	auto case2 = [&]() {
		int fd = query(L, n - 1);
		if (fd != now + 1) {
			right_find(fd);
			if (now < n - 1) left_find(now + 2);
		} else left_find(now + 2), ++tag;
	};
	
	while (now < n - 1) { 
//		cerr << " -> " << L << ' ' << R << '\n';
		if (tag & 1) {
			if (0 < L) case1();
			else if (R < n - 1) case2();
		} else {
			if (R < n - 1) case2();
			else if (0 < L) case1();
		}
		tag += rand();
	}
	
	return res;
}

vector<int> B(int n) {
	vector<int> res(n);
	int L = -1, R;
	for (int i=(1<<14); i; i>>=1) {
		if (L + i < n - 1 && query(0, L + i) == 0) L += i;
	} ++L; R = L;
	int now = 0;
	
	unsigned int tag = 1;
	
	while (L > 1 && R < n - 2) {
		if (tag & 1) {
			int tmp = query(L-2, R);
			if (tmp != now + 1) {
				if (tmp == now + 2) {
					res[--L] = ++now;
					res[++R] = ++now;
				} else {
					res[--L] = ++now;
					res[--L] = ++now;
				}
			} else res[++R] = ++now;
		} else {
			int tmp = query(L, R+2);
			if (tmp != now + 1) {
				if (tmp == now + 2) {
					res[++R] = ++now;
					res[--L] = ++now;
				} else {
					res[++R] = ++now;
					res[++R] = ++now;
				}
			} else res[--L] = ++now;
		}
		tag += rand();
	}
//	

	while (L > 0 && R < n - 1) {
		if (query(L-1, R) != now + 1) res[--L] = ++now;
		else res[++R] = ++now;
	}
	
	while (L > 0) res[--L] = ++now;
	while (R < n - 1) res[++R] = ++now;
	return res;
}

vector<int> perm(int n) {
	if (C == 11 || C == 12) return B(n);
	return bf(n);
}

/*
0 1
10
6 4 0 3 9 2 1 8 5 7
*/

