#include "perm.h"
#include <bits/stdc++.h>
#define _for(i,a,b) for (int i = a; i <= b; ++i)
#define for_(i,a,b) for (int i = a; i >= b; --i)
typedef unsigned long long ull;
typedef long double ldb;
typedef long long ll;
typedef double db;
typedef std::pair <int, int> pii;
typedef std::pair <ll, ll> pll;
const int N = 1e5 + 10;

void init(int c, int t) {
	return;
}
std::vector<int> perm(int n) {
	std::vector <int> p (n, -1), q (n, 0);
	int A0 = n - 1;
	{
		int las = n;
		_for (L, 1, n - 1) {
			int w = query (L, n - 1);
			if (las != w)
				p[L - 1] = w, q[w] = 1;
			las = w;
			if (!w) {
				A0 = L - 1;
				break;
			}
		}
		if (A0 == n - 1)
			p[n - 1] = 0, q[0] = 1;
	}
	{
		int las = n;
		for_ (R, n - 2, A0) {
			int w = query (0, R);
			if (las != w)
				p[R + 1] = w, q[w] = 1;
			las = w;
		}
	}
	{
		int L = 0, R = n - 1;
		int lp = N, rp = N;
		for_ (x, n - 1, 0) if (!q[x]) {
			while (p[L] != -1 && L <= A0) lp = p[L], ++L;
			while (p[R] != -1 && A0 <= R) rp = p[R], --R;
			if (lp > rp) p[L] = x, q[x] = 1, ++L;
			else p[R] = x, q[x] = 1, --R;
		}
	}
	return p;
}
