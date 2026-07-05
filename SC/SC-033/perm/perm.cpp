#include "perm.h"
#include <bits/stdc++.h>
#define fup(i, l, r) for (int i = (l); i <= (r); i++)
#define fdw(i, l, r) for (int i = (l); i >= (r); i--)
using lld = long long;

int n, C;
const int N = 3e4 + 5;
void init(int c, int t) {
	C = c;
	return;
}

std::vector<int> perm(int _n) {
	n = _n;
	std::vector<int> ans(n);
	int p = 0, lst;
	if ((lst = query(0, 0)) > 0) p = 0;
	else if ((lst = query(n - 1, n - 1)) > 0) p = n - 1;
	else {
		int ll = 0, rr = n - 1;
		while (ll < rr) {
			int mid = (ll + rr) >> 1;
			if (query(0, mid) == 0) ll = mid + 1;
			else rr = mid;
		}
		p = ll;
		lst = 1;
	}
	ans[p] = 0;
	
	std::set<int> st;
	int L = p, R = p;
	if (C == 13 || C == 14) {
		fup(x, 1, n - 1) {
			if (L == 0 && R == n - 1) break;
			lst = query(L, R);
			if (lst > x) {
				// assert(st.size());
				ans[*st.begin()] = x;
				st.erase(st.begin());
				continue;
			}
			if ((R == n - 1) || (L && query(0, R) > x)) {
				// in [0..L-1]
				int l = 0, r = L - 1;
				while (l < r) {
					int mid = (l + r + 1) >> 1;
					if ((lst = query(mid, R)) > x) l = mid;
					else r = mid - 1;
				}
				// printf("[%d, %d] %d\n", L, R, l);
				fdw(i, L - 1, l + 1) st.insert(i);
				ans[L = l] = x;
			} else {
				// in [R+1..n-1]
				int l = R + 1, r = n - 1;
				while (l < r) {
					int mid = (l + r) >> 1;
					if ((lst = query(L, mid)) > x) r = mid;
					else l = mid + 1;
				}
				fup(i, R + 1, r - 1) st.insert(i);
				ans[R = l] = x;
			}
		}
	} if (C == 11 || C == 12) {
		fup(x, 1, n - 1) {
			if ((R == n - 1) || (L && query(0, R) > x)) {
				// in [0..L-1]
				ans[--L] = x;
			} else {
				// in [R+1..n-1]
				ans[++R] = x;
			}
		}
	} else {
		fup(x, 1, n - 1) {
			// printf("[%d, %d]\n", L, R);
			if (L == 0 && R == n - 1) break;
			if (lst > x) {
				// assert(st.size());
				ans[*st.begin()] = x;
				st.erase(st.begin());
				continue;
			}
			if ((R == n - 1) || (L && query(0, R) > x)) {
				// in [0..L-1]
				for (--L; L >= 0 && (lst = query(L, R)) == x; --L) st.insert(L);
				ans[L] = x;
			} else {
				// in [R+1..n-1]
				for (++R; R <= n - 1 && (lst = query(L, R)) == x; ++R) st.insert(R);
				ans[R] = x;
			}
		}
	}
	int x = 0;
	for (int y : ans) x = std::max(x, y);
	// for (int x : st) printf("%d\n", s);
	while (st.size()) {
		ans[*st.begin()] = ++x;
		st.erase(st.begin());
	}
	// for (int y : ans) printf("%d ", y);
	// puts("");
	return ans;
}