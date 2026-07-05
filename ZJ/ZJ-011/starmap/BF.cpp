#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

int c;

void init(int c, int t) {
	::c = c;
	return;
}

const int N = 500 + 5, M = N * N;

int d[N];

int n, m, k, p;
int a[M], b[M];

namespace case1 {
	void solve() {
		if ((k & 1) == 0) {
			report(-1);
		}
		for (int i = 1; i <= n; ++i) {
			d[i] = (n - 1) & 1;
		}
		for (int i = 1; i <= m; ++i) {
			d[a[i]] ^= 1;
			d[b[i]] ^= 1;
		}
		int res = 0;
		for (int i = 1; i <= n; ++i) {
			res += d[i];
		}
		report((n * (n - 1) - res) >> 1);
	}
}

namespace case2 {
	int mp[N][N];
	void solve() {
		// for (int i = 1)
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	::n = n, ::m = m, ::k = k, ::p = p;
	for (int i = 1; i <= m; ++i) {
		a[i] = u[i - 1], b[i] = v[i - 1];
	}
	// if (k == 3) {
		case1::solve();
	// }
}
