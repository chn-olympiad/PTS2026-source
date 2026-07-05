#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned char uchar;

namespace {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())

	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }
}

constexpr int fn = 1e6;
constexpr int N = fn + 10;

int tp, T;

void init(int c, int t) {
	tp = c, T = t;
    return;
}

int f[N], g[N];
// f[i] = query(0, i)
// g[i] = query(i, n - 1)
uchar used[N];
vector<int> perm(int n) {
	for (int i = 0; i <= n + 1; ++i) f[i] = g[i] = 0, used[i] = 0;
	vector<int> ans(n, 0);

	int p = n - 2;
	while (p >= 0) {
		if ((f[p] = query(0, p)) == 0) break;
		--p;
	}
	++p;
	// cerr bug(p) bug(f[p]) << endl;

	for (int i = 1; i <= p; ++i) g[i] = query(i, n - 1);

	vector<pair<int, int>> L, R;

	{
		L.clear();
		// L.emplace_back(-1, n);
		int w = n;
		for (int i = 0; i < p; ++i) {
			if (g[i + 1] < w) {
				ans[i] = w = g[i + 1];
				L.emplace_back(i, w);
				used[w] = 1;
				// cerr bug(i) bug(w) << endl;
			}
		}
		L.emplace_back(p, 0);
	}

	{
		R.clear();
		// R.emplace_back(n, n);
		int w = n;
		for (int i = n - 1; i > p; --i) {
			if (f[i - 1] < w) {
				ans[i] = w = f[i - 1];
				R.emplace_back(i, w);
				used[w] = 1;
				// cerr bug(i) bug(w) << endl;
			}
		}
		R.emplace_back(p, 0);
	}

	auto i = L.begin(), j = R.begin(); int val = n - 1;
	auto assign_val = [&](int u) -> void {
		while (val >= 0 && used[val]) --val;
		ans[u] = val--;
		return;
	};
	while (next(i) < L.end() && next(j) < R.end()) {
		if (i->second > j->second) {
			for (int u = i->first + 1; u < i[1].first; ++u) assign_val(u);
			++i;
		}
		else {
			for (int u = j->first - 1; u > j[1].first; --u) assign_val(u);
			++j;
		}
	}
	while (next(i) < L.end()) {
		for (int u = i->first + 1; u < i[1].first; ++u) assign_val(u);
		++i;
	}
	while (next(j) < R.end()) {
		for (int u = j->first - 1; u > j[1].first; --u) assign_val(u);
		++j;
	}

	// #warning cerr
	// for (int i = 0; i < n; ++i) cerr << ans[i] << ' ';
	// cerr << endl;
	// cerr bug(ans[14]) << endl;
	return ans;
}
