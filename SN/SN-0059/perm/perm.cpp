#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

namespace meta {
	int id, T;
}

void init(int c, int t) {
	meta::id = c, meta::T = t;
}

vector<int> construct(int n, auto &range) {
	vector<int> res(n);
	vector<int> free_pos;
	for (int i = 1; i <= n; ++i) {
		if (range[i].first < range[i - 1].first) {
			res[range[i].first] = i - 1;
			for (int j = range[i - 1].first - 1; j > range[i].first; --j) {
				free_pos.push_back(j);
			}
		} else if (range[i].second > range[i - 1].second) {
			res[range[i].second] = i - 1;
			for (int j = range[i - 1].second + 1; j < range[i].second; ++j) {
				free_pos.push_back(j);
			}
		} else {
			res[free_pos.back()] = i - 1;
			free_pos.pop_back();
		}
	}

//	for (int v : res) {
//		clog << v << ' ';
//	}
//	clog << '\n';

	return res;
}

vector<int> perm(int n) {
	vector<pair<int, int>> range(n + 2, {-1, n});
//	static mt19937 engine(chrono::steady_clock::now().time_since_epoch().count());

	auto helper1 = [&]() -> void {
		range[0] = {n, -1};
		for (int i = n - 1; i > 0; --i) {
			if (range[i] == make_pair(-1, n)) {
				range[i] = range[i + 1];
			}
		}
	};

	auto brute_force_2n = [&]() -> void {
		{
			int l = 0, r = n - 1, pos = n;
			while (l <= r) {
				const int mid = (l + r) >> 1;

				const int mex = query(0, mid);

				if (mex == 0) {
					l = mid + 1;
				} else {
					r = mid - 1;
					pos = min(pos, mid);
				}
			}

			range[1] = {pos, pos};
		}

		for (int i = 2; i <= n; ++i) {
			int l = range[i - 1].first, r = range[i - 1].second;

//			clog << "i: " << i << " init: " << l << ' ' << r << '\n';

			while (true) {
				l--;

				if (l >= 0) {
//					clog << "type l:" << l << " " << range[i - 1].second << '\n';
					int mex1 = query(l, range[i - 1].second);
					if (mex1 >= i) {
//						side effects may cause trouble
						range[mex1] = {l, range[i - 1].second};
						i = mex1;
						break;
					}
				}

				r++;
				if (r < n) {
//					clog << "type r:" << range[i - 1].first << " " << r << '\n';
					int mex2 = query(range[i - 1].first, r);
					if (mex2 >= i) {
						range[mex2] = {range[i - 1].first, r};
						i = mex2;
						break;
					}
				}
			}

//			clog << "final: " << range[i].first << ' ' << range[i].second << '\n';
		}

		helper1();
	};

	auto brute_force_n2 = [&]() -> void {
		for (int i = 0; i < n; ++i) {
			for (int j = i; j < n; ++j) {
				const int mex = query(i, j);
				//			clog << i << ' ' << j << ' ' << mex << '\n';

				range[mex].first = max(i, range[mex].first);
				range[mex].second = min(j, range[mex].second);
			}
		}

		helper1();
	};

	auto propertyA = [&]() -> void {
		for (int j = 0; j < n; ++j) {
			const int mex = query(0, j);

			range[mex].first = 0;
			range[mex].second = min(j, range[mex].second);
		}

		helper1();
	};

//	for (int i = 0; i <= n; ++i) {
//		clog << range[i].first << " " << range[i].second << '\n';
//	}

	if (meta::id == 9 || meta::id == 10) {
		propertyA();
	} else {
		brute_force_2n();
	}

	return construct(n, range);
}
