// GZ-026 贵阳市云城中学 王乾隆 
// #include "perm.h"
#include <bits/stdc++.h>
#define X first
#define Y second
#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)
#define mp make_pair
#define pb push_back
using namespace std;
typedef long long int ll;
using pii = pair<int, int>;
constexpr int maxn = 2e5 + 10, mod = 998244353;
int Cid, n, m, rt; vector<int> g[maxn];
int f(int x, int y) {
	if (x == y) return n - 1; 
	else if (x != rt && y != rt) return 0;
	else if (x == rt && y != rt) return 0;
	else if (x != rt && y == rt) return n - 2; // 比不过 x 和它自己 
	return 0;
}
/*
54366 40832 0 1 3
81103 39405 1 0 27456
46767 82292 0 0 4
7067 90397 0 1 27037
22461 42752 0 0 3
47585 36964 1 1 1
6656 42921 1 0 4
7268 8454 0 1 3
6443 18832 0 1 1
35730 98289 0 1 1
35694 45711 0 1 4
92469 54200 0 0 3
94056 60177 0 0 5
*/ 
int a[5], p = 0;
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	scanf("%d%d", &Cid, &n);
	for (int i = 1, u, v; i < n; i++) {
		scanf("%d%d", &u, &v);
		g[u].pb(v), g[v].pb(u);
	}
	rep(i, 1, n) if (g[i].size() > 1) rt = i;
	// cout << rt << "\n"; exit(0);
	scanf("%d", &m);
	while (m--) {
		int s, t, ox, oy, r; p = 0;
		scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r); int ans = 0;
		if (s == t) ans = (f(s, t) <= r);
		else if (s == rt || t == rt) a[++p] = s, a[++p] = t;
		else a[++p] = s, a[++p] = rt, a[++p] = t;
		if (ox && oy) {
			rep(i, 1, p) rep(j, 1, p) if (f(a[i], a[j]) <= r) ++ans;
		}
		else if (!ox) {
			rep(j, 1, p) if (f(s, a[j]) <= r) ++ans;
		}
		else if (!oy) {
			rep(i, 1, p) if (f(a[i], t) <= r) ++ans;
		}
		else ans = (f(s, t) <= r);
		printf("%d\n", ans);
	}
	return 0;
}
