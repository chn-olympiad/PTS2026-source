//GZ-025 贵阳市华师一学校 孙宇宸
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

using ll = long long;
using pii = pair<int, int>;

constexpr int MAXN = 30000 + 1;

int cc;

void init(int c, int t) {
	cc = c;
}

vector<int> perm(int n) {
	map<pii, int> mp;
	auto qu = [&](int l, int r) {
		auto res = mp.emplace(make_pair(l, r), 0);
		if (res.second) {
			return res.first->second = query(l, r);
		}
		return res.first->second;
	};
	auto g0 = [&]() {
		int l = 0, r = n - 1;
		while (l <= r) {
			int mid = (l + r) >> 1;
			if (qu(mid, n - 1)) {
				l = mid + 1;
			} else {
				r = mid - 1;
			}
		}
		return r;
	};
	
	vector<int> ans(n);
	int p0;
	if (cc == 9 || cc == 10) {
		p0 = 0;
	} else {
		p0 = g0();
	}
	int l = p0, r = p0, cur = 1;
	ans[p0] = -1;
	while (cur != n) {
		auto gg = [&]() {
			auto fr = [&]() {
				int lo = r + 1, hi = n - 1;
				while (lo <= hi) {
					int mid = (lo + hi) >> 1;
					if (qu(l, mid) > cur) {
						hi = mid - 1;
					} else {
						lo = mid + 1;
					}
				}
				return lo;
			};
			auto fl = [&]() {
				int lo = 0, hi = l - 1;
				while (lo <= hi) {
					int mid = (lo + hi) >> 1;
					if (qu(mid, r) > cur) {
						lo = mid + 1;
					} else {
						hi = mid - 1;
					}
				}
				return hi;
			};
			auto res = fl();
			if (res >= 0) {
				return make_pair(res, qu(res, r));
			}

			res = fr();
			return make_pair(res, qu(l, res));
		};
		auto res = gg();
		int nxtp = res.first, nmx = res.second;
		ans[nxtp] = cur;
		if (nxtp < l) {
			int p = nxtp + 1;
			for (int i = cur + 1; i < nmx; ++i) {
				while (ans[p]) {
					++p;
				}
				ans[p++] = i;
			}
			l = nxtp;
		} else {
			int p = nxtp - 1;
			for (int i = cur + 1; i < nmx; ++i) {
				while (ans[p]) {
					--p;
				}
				ans[p--] = i;
			}
			r = nxtp;	
		}
		cur = nmx;
	}
	ans[p0] = 0;
	return ans;
}
