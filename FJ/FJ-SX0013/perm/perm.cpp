#include "perm.h"
#include <bits/stdc++.h>
#define eb emplace_back
#define sz(x) int((x).size())
#define all(x) (x).begin(), (x).end()

using namespace std;
using LL = long long;

const int N = 3e4 + 10, inf = 1e9 + 10;
int pre[N], suf[N];
int id;

void init(int c, int t) {
	id = c;
	return;
}

vector<int> get_perm(int n) {
	vector<int> p(n, -1), vis(n, 0);
	p[0] = pre[0];
	for (int i = 1; i < n; i++) {
		if (pre[i] < pre[i - 1]) p[i] = pre[i];
	}
	p[n - 1] = suf[n - 1];
	for (int i = n - 2; i >= 0; i--) {
		if (suf[i] < suf[i + 1]) p[i] = suf[i];
	}
	vector<pair<int, int>> res;
	set<int> st;
	for (int i = 0; i < n; i++) {
		if (p[i] == -1) {
			res.eb(max(pre[i], suf[i]), i);
		}
		else {
			vis[p[i]] = 1;
		}
	}
	for (int i = 0; i < n; i++) {
		if (!vis[i]) st.emplace(i);
	}
	sort(all(res), greater<>());
	for (auto [x, y] : res) {
		auto it = st.upper_bound(x);
		st.erase(it);
		p[y] = *it;
	}
	// for (int i = 0; i < n; i++) {
	// 	clog << p[i] << " \n"[i == n - 1];
	// }
	return p;
}

namespace BF {
	vector<int> solve(int n) {
		memset(pre, 0, sizeof pre);
		memset(suf, 0, sizeof suf);
		pre[n - 1] = suf[0] = 0;
		int k = n - 1;
		for (int i = 0; i < n - 1; i++) {
			pre[i] = query(i + 1, n - 1);
			if (pre[i] == 0) {
				k = i;
				break;
			}
		}
		for (int i = k + 1; i < n; i++) {
			suf[i] = query(0, i - 1);
		}
		return get_perm(n);
	}
}

std::vector<int> perm(int n) {
	return BF::solve(n);
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static && echo OK && time ./perm
*/