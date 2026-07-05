#include "perm.h"
#include <bits/stdc++.h>

const int N = 1010;
int C, T;
struct Info {
	int l, r, val;
} a[N];

void init(int c, int t) {
	C = c, T = t;
}

std::vector<int> perm(int n) {
	if (C <= 3) {
		int p = 0;
		for (int i = 0; i < n; ++i)
			for (int j = i; j < n; ++j)
				a[++p] = { i, j, query(i, j) };
		std::vector <int> ans(n), fr(n), ba(n);
		for (int i = 0; i < n; ++i) ans[i] = i;
		do {
			fr[0] = ans[0];
			for (int i = 1; i < n; ++i) fr[i] = std::min(fr[i - 1], ans[i]);
			ba[n - 1] = ans[n - 1];
			for (int i = n - 2; ~i; --i) ba[i] = std::min(ba[i + 1], ans[i]);
			bool ok = 1;
			for (int i = 1; i <= p; ++i) {
				int le = a[i].l, ri = a[i].r;
				int resl = le == 0 ? n : fr[le - 1];
				int resr = ri == n - 1 ? n : ba[ri + 1];
				if (std::min(resl, resr) != a[i].val) {
					ok = 0;
					break;
				}
			}
			if (ok) break;
		} while (std::next_permutation(ans.begin(), ans.end())) ;
		return ans;
	} else if (C == 11 || C == 12) {
		std::vector <int> ans(n);
		int pos = n - 1;
		for (int i = 1; i < n; ++i) {
			ans[i - 1] = query(i, n - 1);
			if (ans[i - 1] == 0) {
				pos = i - 1;
				break;
			}
		}
		for (int i = n - 1; i > pos; --i)
			ans[i] = query(0, i - 1);
		return ans;
	} else {
		std::vector <int> ans(n);
		for (int i = 0; i < n; ++i) ans[i] = i;
		return ans;
	}
}