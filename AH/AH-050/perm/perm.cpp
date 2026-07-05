#include "perm.h"
#include <bits/stdc++.h>
#define rep(i, l, r) for (int i = (l); i <= (r); ++ i)
#define per(i, l, r) for (int i = (l); i >= (r); -- i)
using namespace std;
void init(int c, int t) {}
vector <int> perm(int n) {
	vector <int> ans(n, -1);
	int l = 0, r = n - 1, pos0 = 114514;
	while (l <= r) {
		int mid = (l + r) / 2;
		if (query(0, mid) >= 1) {
			pos0 = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	} // log2(n) times
	ans[pos0] = 0;
	int exp = 1, L = pos0, R = pos0;
	while (exp <= n - 1) {
		int l = 0, r = L - 1, pos_exp = 1919810, lst_qans = 114514;
		while (l <= r) {
			int mid = (l + r) / 2;
			int tmp = query(mid, R);
			if (tmp > exp) {
				lst_qans = tmp;
				pos_exp = mid;
				l = mid + 1;
			} else {
				r = mid - 1;
			}
		} // k*log2(n-[L,R]) times
		if (pos_exp == 1919810) {
			l = R + 1, r = n - 1;
			while (l <= r) {
				int mid = (l + r) / 2;
				int tmp = query(L, mid);
				if (tmp > exp) {
					lst_qans = tmp;
					pos_exp = mid;
					r = mid - 1;
				} else {
					l = mid + 1;
				}
			} // (1-k)*log2(n-[L,R]) times
			R = pos_exp;
		} else {
			L = pos_exp;
		}
		if (pos_exp == 1919810) {
			break;
		}
		-- lst_qans;
		ans[pos_exp] = exp;
		rep(i, L, R) {
			if (ans[i] == -1) {
				if (exp + 1 <= lst_qans) {
					ans[i] = ++ exp;
				} else {
					break;
				}
			}
		}
		++ exp;
	}
	// total: at most n*log2(n) times
	return ans;
}
