#include "perm.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#include <queue>
#include <set>
#include <map>

#define MAXN (30000+24)

typedef std::vector<int> Vec;

int C;

void init(int c, int t) {
	// Nescio cur loces hoc functionem.
	::C = c;
    return;
}

int a[MAXN], n;
bool used[MAXN];

int find_piv(bool &right) {
	int L = -1, R = n - 1;
	while (L < R) {
		int mid = (L + R + 1) >> 1;
		int q = query(0, mid);
		if (q != 0) {
			R = mid - 1;
		} else {
			L = mid;
		}
		right = q == 1;
	}
	return L + 1;
}

int stk[MAXN], sl;

void solve1(int piv) {
	bool right = false;
	if (piv == -1) {
		piv = find_piv(right);
	}
	int L = piv, R = piv, cur = 1;
	sl = 0;
	a[piv] = 0;
	while (L != 0 || R != n - 1) {
		right = L == 0 || (query(L, n - 1) != cur);
		if (right) {
			int start = R;
			for (;;) {
				int q = query(L, ++R);
				if (q != cur) {
					a[R] = cur;
					for (++cur; cur != q; ++cur) {
						a[stk[--sl]] = cur;
					}
					break;
				} else {
					stk[sl++] = R;
				}
			}
		} else {
			int start = L;
			for (;;) {
				int q = query(--L, R);
				if (q != cur) {
					a[L] = cur;
					for (++cur; cur != q; ++cur) {
						a[stk[--sl]] = cur;
					}
					break;
				} else {
					stk[sl++] = L;
				}
			}
		}
	}
	return;
}

void solve2() {
	bool right = false;
	int piv = find_piv(right);
	int L = piv, R = piv, cur = 1;
	while (L != 0 && R != n - 1) {
		int q = query(L, ++R);
		if (q == cur) {
			for (;;) {
				int nq = query(--L, R);
				a[L] = cur;
				if (nq == cur + 1) {
					++cur;
				} else {
					a[L] = cur;
					a[R] = cur + 1;
					cur += 2;
					break;
				}
			}
		} else {
			a[R] = cur;
			cur = q;
		}
	}
	while (L != 0) {
		a[--L] = cur++;
	}
	while (R != n - 1) {
		a[++R] = cur++;
	}
	a[piv] = 0;
	return;
}

std::vector<int> perm(int n) {
	::n = n;
	memset(a, -1, sizeof a);
	memset(used, 0, sizeof used);
	if (C <= 8) solve1(-1);
	else if (C <= 10) solve1(0);
	else if (C <= 12) solve2();
	else solve1(-1);
	std::vector<int> ans(n);
	for (int i = 0; i < n; ++i) {
		ans[i] = a[i];
	}
	return ans;
}