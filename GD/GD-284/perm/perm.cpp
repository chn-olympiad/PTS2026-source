#include "perm.h"
#include <bits/stdc++.h>

typedef long long ll;
int C, T;
int vio[15][15];
int left[30005], right[30005], id[30005];
bool unshown[30];
bool ok[30005];

void init(int c, int t) {
	C = c, T = t;
    return;
}

struct Node {
	int id;
	bool operator<(const Node &o) const {
		return right[id] > right[o.id];
	}
};

std::vector<int> vio_1_3(int n) {
	for (int i = 0; i < n; ++i) {
		for (int j = i; j < n; ++j) {
			vio[i][j] = query(i, j);
		}
	}
	std::vector<int> ans(n);
	for (int i = 0; i < n; ++i) ans[i] = i;
	auto check = [&]() {
//		for (auto i : ans) std::cerr << i << " ";
//		std::cerr << " is being checked\n";
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j < n + 10; ++j) unshown[j] = true;
			int now = 0;
			for (int j = i; j < n; ++j) {
				unshown[ans[j]] = false;
				while (!unshown[now]) ++now;
				if (vio[i][j] != now) {
//					std::cerr << "UNOK " << i << " " << j << " with " << vio[i][j] << " and " << now << "\n";
					return false;
				}
			}
		}
		return true;
	};
	do {
//		std::cerr << "NXP\n";
		if (check()) break;
	} while (std::next_permutation(ans.begin(), ans.end()));
//	for (auto i : ans) std::cerr << i << " ";
//	std::cerr << "\n";
	return ans;
}

std::vector<int> perm(int n) {
//	if (C <= 3) {
//		return vio_1_3(n);
//	}
	for (int i = 0; i < n; ++i) left[i] = 0, right[i] = n - 1, id[i] = i, ok[i] = 0;
	std::vector<int> ans(n, -1);
	int l = 0, r = n - 1, p = 0;
	auto qu = [&](const auto &x, const auto &y) {
		if (x > y) return 0;
		return query(x, y);
	};
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (qu(0, mid) == 0) {
			l = mid + 1;
		} else {
			r = mid - 1;
			p = mid;
		}
	}
	ans[p] = 0;
	ok[0] = 1;
	int x = p, y = p, last = 0;
	while (x != 0 || y != n - 1) {
//		std::cerr << "x = " << x << ", " << "y = " << y << "\n";
		int now = qu(x, y);  // We are getting now's number
		int _x = x, _y = y;
		if (query(0, y) == now) {
			// then bisect y
			int l = y, r = n - 1;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (qu(x, mid) == now) {
					l = mid + 1;
				} else {
					r = mid - 1;
					p = mid;
				}
			}
			y = p;
		} else {
			// then bisect x
			int l = 0, r = x;
			while (l <= r) {
				int mid = (l + r) >> 1;
				if (qu(mid, y) == now) {
					r = mid - 1;
				} else {
					l = mid + 1;
					p = mid;
				}
			}
			x = p;
		}
		ans[p] = now;
		for (int i = last + 1; i < now; ++i) {
			left[i] = std::max(left[i], _x);
			right[i] = std::min(right[i], _y);
		}
		ok[now] = 1;
		last = now;
	}
	std::sort(id, id + n, [](const auto &a, const auto &b) {
		return left[a] == left[b] ? right[a] < right[b] : left[a] < left[b];
	});
//	std::cerr << "\n";
	
//	for (auto i : ans) std::cerr << i << " ";
//	std::cerr << "\n\n";
	
	std::priority_queue<Node> q;
	int now = 0;
	for (int i = 0; i < n; ++i) {
		if (~ans[i]) continue;
		while (now < n && left[id[now]] <= i) {
			if (!ok[id[now]])
				q.push({id[now]});
			++now;
		}
//		if (q.empty()) std::cerr << "SOB\n";
		int id = q.top().id; q.pop();
		ans[i] = id;

	}
//	std::cerr << "\n";
//	for (int i = 0; i < n; ++i) {
//		if (!ok[i]) std::cerr << "!OK " << i << ": " << left[i] << ", " << right[i] << "\n";
//	}
//	std::cerr << "\n";
	
//	for (auto i : ans) std::cerr << i << " ";
//	std::cerr << "\n\n";
//		for (int i = 0; i < n; ++i) {
//			for (int j = 0; j < n; ++j) {
//				if (j < i) std::cerr << "0 ";
//				else std::cerr << query(i, j) << " ";
//			}
//			std::cerr << "\n";
//		}
	return ans;
}
