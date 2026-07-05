#ifndef D
#include "perm.h"
#endif
#include <cstdint>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <utility>
#include <vector>

using u32 = uint32_t;
using u64 = uint64_t;
using i32 = int32_t;
using i64 = int64_t;

bool isA = false, isB = false, isC = false;
std::mt19937_64 rnd(std::random_device{}());

void init(int c, int t) {
	if (9 <= c && c <= 10) {
		isA = true;
	} else if (11 <= c && c <= 12) {
		isB = true;
	} else if (13 <= c && c <= 14) {
		isC = true;
	}
}

#ifdef D
int query(int l, int r) {
	std::cout << "mex[" << l << "," << r << "]: ";
	int ret;
	std::cin >> ret;
	return ret;
}
#endif

std::map<std::pair<int, int>, int> guessed;
void guessedinit(int n) {
	guessed.clear();
	guessed[std::make_pair(0, n - 1)] = n;
}
int qq(int l, int r) {
	#ifdef D
	std::cerr << "qq " << l << ' ' << r << std::endl;
	#endif
	if (guessed.find(std::make_pair(l, r)) != guessed.end()) {
		return guessed[std::make_pair(l, r)];
	}
	return guessed[std::make_pair(l, r)] = query(l, r);
}

class DSU {
private:
	std::vector<int> p;
public:
	void init(int _n) {
		p.resize(_n);
		std::iota(p.begin(), p.end(), 0);
	}
	int fnd(int x) {
		if (x == p[x]) {
			return x;
		}
		return p[x] = fnd(p[x]);
	}
	void ban(int x) { p[x] = x + 1; }
} dsu;

std::vector<int> perm(int n) {
	if (isA == true) {
		std::vector<int> qs(n), ans(n);
		qs[0] = 0, qs[n - 1] = n;
		for (int i = 1; i < n - 1; ++i) {
			qs[i] = qq(0, i);
		}
		std::set<int> unf;
		for (int i = 1; i <= n - 1; ++i) {
			unf.emplace(i);
		}
		for (int i = 1; i <= n - 1; ++i) {
			if (qs[i] != qs[i - 1]) {
				ans[i] = qs[i - 1];
				unf.erase(ans[i]);
			}
		}
		for (int i = 1; i <= n - 1; ++i) {
			if (ans[i] == 0) {
				ans[i] = *unf.begin();
				unf.erase(unf.begin());
			}
		}
		return ans;
	}
	guessedinit(n);
	dsu.init(n);
	// find 0
	int l = 0, r = n - 1;
	while (l != r) {
		int mid = (l + r) >> 1;
		int m = qq(l, mid);
		if (m != 0) {
			r = mid;
		} else {
			l = mid + 1;
		}
	}
	// gues sperm
	int pos0 = l;
	std::vector<int> ans(n, 0);
	std::set<int> unf;
	for (int i = 1; i < n; ++i) {
		unf.emplace(i);
	}
	int lastans = 1, rightuntil = 0, leftuntil = 0;
	while (l != 0 || r != n - 1) {
		bool right = ((l == 0) || (lastans <= rightuntil));
		if (right == false && lastans > leftuntil) {
			if (lastans == rightuntil + 1) {
				if (qq(0, r) == lastans) { // left?
					right = true;
				} else {
					leftuntil = qq(0, r) - 1;
				}
			} else if (lastans == leftuntil + 1) {
				if (qq(l, n - 1) != lastans) { // right?
					right = true;
					rightuntil = qq(l, n - 1) - 1;
				}
			} else {
				if (rnd() & 1) {
					if (qq(0, r) == lastans) { // left?
						right = true;
					} else {
						leftuntil = qq(0, r) - 1;
					}
				} else {
					if (qq(l, n - 1) != lastans) { // right?
						right = true;
						rightuntil = qq(l, n - 1) - 1;
					}
				}
			}
		}
		if (right == false) {
			int l1 = l - 1;
			while (qq(l1, r) == lastans) {
				--l1;
			}
			ans[l1] = lastans, unf.erase(lastans);
			int cur = qq(l1, r);
			for (int i = l1 + 1; unf.empty() == false && *unf.begin() < cur; i = dsu.fnd(i)) {
				if (ans[i] != 0 || i == pos0) {
					dsu.ban(i);
					continue;
				}
				ans[i] = *unf.begin();
				unf.erase(unf.begin());
				dsu.ban(i);
			}
			l = l1, lastans = cur;
		} else {
			int r1 = r + 1;
			while (qq(l, r1) == lastans) {
				++r1;
			}
			ans[r1] = lastans, unf.erase(lastans);
			int cur = qq(l, r1);
			for (int i = l; unf.empty() == false && *unf.begin() < cur; i = dsu.fnd(i)) {
				if (ans[i] != 0 || i == pos0) {
					dsu.ban(i);
					continue;
				}
				ans[i] = *unf.begin();
				unf.erase(unf.begin());
				dsu.ban(i);
			}
			r = r1, lastans = cur;
		}
	}
	return ans;
}

#ifdef D
int main() {
	int c, t;
	std::cin >> c >> t;
	init(c, t);
	while (t--) {
		std::cout << "n=";
		int n;
		std::cin >> n;
		std::cerr << "guess began" << std::endl;
		auto ans = perm(n);
		std::cerr << "guess end" << std::endl;
		std::cout << "ans=[";
		for (auto it = ans.begin(); it != ans.end(); ++it) {
			std::cout << *it;
			if (it != std::prev(ans.end())) {
				std::cout << ' ';
			}
		}
		std::cout << "]" << std::endl;
	}
	return 0;
}
#endif

/*
1 1
8
2 3 1 4 0 6 7 5
[0,4] 5 	_ _ _ _ 0 _ _ _
[3,4] 1 	_ _ _ _ 0 _ _ _
[2,4] 2 	_ _ 1 _ 0 _ _ _
(0,4) 5 	_ _ 1 _ 0 _ _ _
[1,4] 2 	_ _ 1 _ 0 _ _ _
[0,4] 5 	2 4 1 3 0 _ _ _
(0,7) 8 	2 4 1 3 0 _ _ _
[0,5] 5 	2 4 1 3 0 _ _ _
[0,6] 5 	2 4 1 3 0 _ _ _
(0,7) 8 	2 4 1 3 0 6 7 5
*/

/*
1 1
8
2 5 1 4 0 6 3 7
[0,4] 3 	_ _ _ _ 0 _ _ _
[3,4] 1 	_ _ _ _ 0 _ _ _
[2,4] 2 	_ _ 1 _ 0 _ _ _
(0,4) 3 	_ _ 1 _ 0 _ _ _
[1,4] 2 	_ _ 1 _ 0 _ _ _
(0,4) 3 	2 _ 1 _ 0 _ _ _
(0,7) 8 	2 _ 1 _ 0 _ _ _
[0,5] 3 	2 _ 1 _ 0 _ _ _
[0,6] 7 	2 4 1 5 0 6 3 _
(0,7) 8 	2 5 1 4 0 6 3 7
*/
