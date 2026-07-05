#include "perm.h"
#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

int cid;

void init(int c, int t) {
	cid = c;
}

std::vector<int> perm(int n) {
	std::map<std::pair<int, int>, int> res;
	auto test = [&](int l, int r) -> int {
		if (res.count({l, r})) { return res[{l, r}]; }
		return res[{l, r}] = query(l, r);
	};

	int pl = 0, pr = n;
	for (; pl + 1 < pr; ) {
		int m = (pl + pr) >> 1;
		if (test(pl, m - 1)) {
			pr = m;
		} else {
			pl = m;
		}
	}
	pr = pl;

	std::vector<int> p(n, -1);
	std::set<int> s;
	int mex = 1;
	p[pl] = 0;
	for (; mex != n; ) {
		if (pl > 0 && test(0, pr) != mex) {
			do { s.insert(--pl); } while (test(pl, pr) == mex);
			p[pl] = mex, s.erase(pl);
			for (int i = mex + 1; i < test(pl, pr); i++) {
				p[*s.begin()] = i, s.erase(s.begin());
			}
			mex = test(pl, pr);
		} else {
			do { s.insert(++pr); } while (test(pl, pr) == mex);
			p[pr] = mex, s.erase(pr);
			for (int i = mex + 1; i < test(pl, pr); i++) {
				p[*s.begin()] = i, s.erase(s.begin());
			}
			mex = test(pl, pr);
		}
	}
	return p;
}
