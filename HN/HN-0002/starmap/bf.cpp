#include "starmap.h"
#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))
#define sz(a) (int)(a.size())

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}
template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}

const int kN = 505;

int n, m, k, p;

vector<int> G[kN];

void init(int c, int t) {
	
}

void starmap(int _n, int _m, int _k, int _p, vector<int> u, vector<int> v) {
	n = _n, m = _m, k = _k, p = _p;
	L(i, 1, n) G[i].clear();
	L(i, 0, m - 1) {
		G[u[i]].epb(v[i]), G[v[i]].epb(u[i]);
	}
	int ans = 0;
	if (!(k & 1)) {
		ans = n * (n - 1) / 2;
		if (!(k * (k - 1) / 2 & 1)) {
			if ((ans & 1) != (m & 1)) --ans;
		}
	} else {
		int t = 0;
		L(i, 1, n) {
			if ((sz(G[i]) & 1) != (n - 1 & 1)) {
				++t;
			}
		}
		ans = n * (n - 1) / 2 - t / 2;
		if (!(k * (k - 1) / 2 & 1)) {
			if ((ans & 1) != (m & 1)) {
				if (t) --ans;
				else ans -= 3;
			}
		}
	}
	report(ans);
}
