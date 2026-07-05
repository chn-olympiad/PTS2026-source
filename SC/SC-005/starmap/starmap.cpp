#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define rep(i, x, y) for (int i = (x); i <= (y); i++)
#define per(i, x, y) for (int i = (x); i >= (y); i--)
const int N = 505;
int H, E[N][N], d[N];
set<int> e[N];
void init(int c, int t) {
	H = c;
	return ;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	memset(E, 0, sizeof E);
	vector<vector<int> > ans;
	if (H >= 5 && H <= 7) {
		rep (i, 0, n + 2) e[i].clear(), d[i] = n - 1;
		rep (i, 1, n) {
			rep (j, 1, n) if (j ^ i) e[i].insert(j);
		}
		rep (i, 0, m - 1) {
			E[u[i]][v[i]] = E[v[i]][u[i]] = 1;
			e[u[i]].erase(v[i]), e[v[i]].erase(u[i]);
			d[u[i]]--, d[v[i]]--;
		}
		set<pair<int, int> > pq;
		rep (i, 1, n) pq.insert({d[i], i});
		while ((*pq.rbegin()).first >= 2) {
			int o = (*pq.rbegin()).second;
			int x = *e[o].begin(), y = *e[o].rbegin();
			e[o].erase(x), e[o].erase(y), m += 2;
			e[y].erase(o), e[x].erase(o);
			pq.erase({d[o], o}), pq.erase({d[x], x}), pq.erase({d[y], y});
			d[o] -= 2;
			if (e[x].count(y)) {
				m++;
				e[x].erase(y), e[y].erase(x); d[x] -= 2, d[y] -= 2;
			} else {
				m--;
				e[x].insert(y), e[y].insert(x); 
			}
			pq.insert({d[o], o}), pq.insert({d[x], x}), pq.insert({d[y], y});
			ans.push_back({x, y, o});
		}
		report(m);
		rep (i, 0, (int)ans.size() - 1) invert(ans[i]);
		return ;
	}
	rep (i, 0, m - 1) {
		E[u[i]][v[i]] = E[v[i]][u[i]] = 1;
	}
 	int mxm = m, Ans = 0;
	rep (o, 1, p) {
		int F = (1 << n) - 1, mx = -1e9, T;
		rep (S, 0, F) {
			if (__builtin_popcount(S) != k) continue;
			vector<int> vec; int res = 0;
			rep (i, 0, n - 1) if ((S >> i) & 1) vec.push_back(i + 1);
			for (auto to : vec) for (auto o : vec) if (o < to) {
				if (E[to][o]) res--;
				else res++;
			}
			if (res > mx) mx = res, T = S;
		}
		m += mx;
		if (m > mxm) Ans = o, mxm = m;
		vector<int> vec;
		rep (i, 0, n - 1) if ((T >> i) & 1) vec.push_back(i + 1);
		for (auto to : vec) for (auto o : vec) if (o < to) {
			E[to][o] ^= 1, E[o][to] ^= 1;
		}
		ans.push_back(vec);
	}
	report(mxm);
	rep (i, 0, Ans - 1) invert(ans[i]);
	return ;
}
//signed main() {
//	freopen("starmap4.in", "r", stdin);
//    freopen("starmap.out", "w", stdout);
//	int c, t; cin >> c >> t;
//	while (t--) {
//		int n, m, k, p; cin >> n >> m >> k >> p;
//		vector<int> u(m, 0), v(m, 0);
//		rep (i, 0, m - 1) cin >> u[i] >> v[i];
//		starmap(n, m, k, p, u, v);
//	}
//}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
g++ starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/