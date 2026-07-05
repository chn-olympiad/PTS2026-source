#include "starmap.h"
// #include "grader.cpp"
#include <bits/stdc++.h>
#define _for(i,a,b) for (int i = a; i <= b; ++i)
#define for_(i,a,b) for (int i = a; i >= b; --i)
typedef unsigned long long ull;
typedef long double ldb;
typedef long long ll;
typedef double db;
typedef std::pair <int, int> pii;
typedef std::pair <ll, ll> pll;
typedef std::array <int, 3> A3;

void init(int c, int t) {

	return;
}

int N;
std::vector <ll> G;
std::vector <ll> F;

std::set <ll> vis;
std::vector <ll> tmp, ans;
ll maxans;

void DFS (int i) {
	if (i == F.size ()) return;
	DFS (i + 1);
	_for (u, 1, N) if ((F[i] >> u) & 1)
		G[u] ^= F[i];
	ll U = 0, W = 0;
	_for (u, 1, N)
		W = (W << (u - 1)) | ((G[u] >> 1) & U), U = (U << 1 | 1);
	if (vis.find (W) == vis.end ()) {
		vis.insert (W);
		tmp.emplace_back (F[i]);
		if (__builtin_popcountll (W) > maxans)
			maxans = __builtin_popcountll (W), ans = tmp;
		DFS (i + 1);
		tmp.pop_back ();
	}
	_for (u, 1, N) G[u] ^= F[i];
	return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
	std::vector<int> v) {
	N = n, maxans = m, ans.clear ();
	G = std::vector <ll> (n + 1, 0);
	_for (i, 0, m - 1) {
		G[u[i]] |= (1ll << v[i]);
		G[v[i]] |= (1ll << u[i]);
	}
	if (k == 2) {
		report (n * (n - 1) / 2);
		_for (i, 1, n) _for (j, i + 1, n) if (!((G[i] >> j) & 1))
			invert (std::vector <int> { i, j });
		return;
	}
	int U = (1 << n) - 1; F.clear ();
	_for (S, 0, U) if (__builtin_popcount (S) == k)
		F.emplace_back (S * 2);
	DFS (0);
	report (maxans);
	for (auto f : ans) {
		std::vector <int> p;
		_for (i, 1, N) if ((f >> i) & 1)
			p.emplace_back (i);
		invert (p);
	}
	return;
}
