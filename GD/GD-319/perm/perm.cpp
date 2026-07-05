#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define fi first
#define se second
typedef pair<int, int> pii;
typedef pair<pii, int> ppi;
int _c, N;
void init(int c, int t) {
    _c = c;
	return;
}
map<pii, pii> vis;
int qry(int l, int r) {
	if (vis[{l, r}].fi) return vis[{l, r}].se;
	int t = query(l, r);
	if (t) vis[{0, l - 1}] = vis[{r + 1, N - 1}] = {1, 0};
	vis[{l, r}] = {1, t};
	return t;
}
vector<int> perm(int n) {
	N = n;
	vis.clear(); vis[{0, n - 1}] = {1, n};
	vector<int> an(n, 0), pos(n, -1);
	set<int> unu;
	if (9 <= _c && _c <= 12) {
		int pos0 = 0;
		for (int i = n - 2; i >= 0; --i) {
			an[i + 1] = qry(0, i);
			if (an[i + 1] == 0) {
				pos0 = i + 1;
				break;
			}
		}
		for (int i = 1; i <= pos0; ++i)
			an[i - 1] = qry(i, n - 1);
		return an;
	}
	for (int i = 0; i < n; ++i)
		unu.emplace(i);
	an[0] = qry(1, n - 1), an[n - 1] = qry(0, n - 2);
	unu.erase(0), unu.erase(n - 1);
	pos[an[0]] = 0, pos[an[n - 1]] = n - 1;
	int l = 1, r = n - 2, vlr = 1, mid;
	if (~pos[0]) {
		l = r = pos[0];
	} else {
		while (l < r) {
			mid = (l + r) >> 1;
			if (qry(l, mid)) r = mid;
			else l = mid + 1;
		}
		an[l] = 0;
		unu.erase(l);
	}
	for (int i = 1; i < n; ++i) {
		if (~pos[i]) {
			l = min(l, pos[i]), r = max(r, pos[i]);
			vlr = qry(l, r);
			continue;
		}
		if (vlr > i) {
			int x = *unu.lower_bound(l);
			an[x] = i;
			unu.erase(x);
			continue;
		}
		if (0 < l && qry(0, r) > i) {
			int x = 1, y = l - 1;
			while (x < y) {
				mid = (x + y + 1) >> 1;
				if (qry(mid, r) > i) x = mid;
				else y = mid - 1;
			}
			an[x] = i;
			unu.erase(x);
			l = x;
			vlr = qry(l, r);
		} else {
			int x = r + 1, y = n - 2;
			while (x < y) {
				mid = (x + y) >> 1;
				if (qry(l, mid) > i) y = mid;
				else x = mid + 1;
			}
			an[x] = i;
			unu.erase(x);
			r = x;
			vlr = qry(l, r);
		}
	}
    return an;
}

// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
