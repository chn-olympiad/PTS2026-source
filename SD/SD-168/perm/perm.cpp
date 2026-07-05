#include "perm.h"

#include<bits/stdc++.h>

namespace shc_ {
	int c, t;
	int n;
	int i;
	std::unordered_map<int, int> q[30010];
	int L[30010], R[30010];
	int query(int l, int r) {
		if (l == 0 && r == n - 1) return n;
		if (q[l].count(r)) {
			return q[l][r];
		}
		int v = ::query(l, r);
		if (c < 9)
		for (int j = i; j < v; j++) {
			L[i] = std::max(L[i], l);
			R[i] = std::min(R[i], r);
		}
		return q[l][r] = v;
	}
	int find0(int l, int r) {  				// log2 n
		if (l == r) {
			return l;
		}
		int mid = l + r >> 1;
		int res = query(l, mid);
		if (res == 0) {
			return find0(mid + 1, r);
		} else {
			return find0(l, mid);
		}
	}
	int findL(int val, int l, int r, int x) {
		if (l == r) {
			return l;
		}
		int mid = l + r >> 1;
		int res = query(mid + 1, x);
		if (res > val) {
			return findL(val, mid + 1, r, x);
		}
		return findL(val, l, mid, x);
	}
	int findR(int val, int l, int r, int x) {
		if (l == r) {
			return l;
		}
		int mid = l + r >> 1;
		int res = query(x, mid);
		if (res > val) {
			return findR(val, l, mid, x);
		}
		return findR(val, mid + 1, r, x);
	}
	int find(int val, int x, int y) {			// log2 n
		int tmp = -1;
		if (x > L[val]) {
			tmp = query(L[val], y);
			if (tmp > val) {
				return findL(val, L[val], x - 1, y);
			}
		}
		if (tmp <= val && y < R[val]) {
			return findR(val, y + 1, R[val], x);
		}
	}
};

void init(int c, int t) {
	shc_::c = c;
	shc_::t = t;
}


std::vector<int> perm(int n) {				// log2 n + (n - 1) * (log2 n + 1) = 7 + 99 * 8
	std::vector<int> ans(n, -1);
	for (int i = 0; i <= n; i++)  {
		shc_::L[i] = 0, shc_::R[i] = n - 1;
	}
	shc_::n = n; 
	for (int i = 0; i <= shc_::n; i++) {
		shc_::q[i].clear();
	}
	int pos0 = (shc_::c == 9 || shc_::c == 10) ? 0 : shc_::find0(0, n - 1);
	ans[pos0] = 0;
	int l, r; l = r = pos0;
//	printf("--find 0 : %d\n", pos0);
	for (int i = 1; i < n; ) {
		shc_::i = i;
		int pos = shc_::find(i, l, r);
		ans[pos] = i;
//		printf("--find %d : %d\n", i, pos);
		l = std::min(l, pos);
		r = std::max(r, pos);
		int nex = shc_::query(l, r);					// 1
		i++;
		for (int j = l; j < r && i < nex; j++) {
			if (ans[j] == -1) {
				ans[j] = i++;
			}
		}
	}
//	for (int x : ans) {
//		std::cout << x << ' ';
//	}
	return ans;
}
/*
1~3		50		5*3		= 15
4~8		800		3.28*5	= 16.4
9~10	30000	5*2     = 10
11~20   480000  1.2*10  = 12
						= 53.4
*/
