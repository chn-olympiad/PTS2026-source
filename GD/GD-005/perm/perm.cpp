#include <bits/stdc++.h>
#include "perm.h"
#define fst first
#define scd second
#define pb emplace_back
#define mkp make_pair
#define mems(a, x) memset((a), (x), sizeof(a))

using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;
using ldb = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

int query(int l, int r);

void init(int c, int t) {}

const int maxn = 30030;

int fa[maxn];

int find(int x) {
	return fa[x] == x ? x : fa[x] = find(fa[x]);
}

vector<int> perm(int n) {
	int lst = n;
	vector<int> ans(n, -1), a(n, -1);
	int p = n - 1;
	for (int i = 1; i < n; ++i) {
		int x = query(i, n - 1);
		if (x != lst) {
			ans[i - 1] = x;
			a[x] = i - 1;
		}
		lst = x;
		if (x == 0) {
			p = i - 1;
			break;
		}
	}
	ans[p] = 0;
	a[0] = p;
	lst = n;
	for (int i = n - 2; i >= p; --i) {
		int x = query(0, i);
		if (x != lst) {
			ans[i + 1] = x;
			a[x] = i + 1;
		}
		lst = x;
	}
	for (int i = 0; i < n; ++i) {
		fa[i] = (ans[i] == -1 ? i : i + 1);
	}
	fa[n] = n;
	int l = a[0], r = a[0];
	for (int i = 1; i < n; ++i) {
		if (a[i] != -1) {
			l = min(l, a[i]);
			r = max(r, a[i]);
		} else {
			int x = find(l);
			ans[x] = i;
			fa[x] = x + 1;
		}
	}
	return ans;
}

