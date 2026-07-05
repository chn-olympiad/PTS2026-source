#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define rep(i, x, y) for (int i = (x); i <= (y); i++)
#define per(i, x, y) for (int i = (x); i >= (y); i--)
pair<int, int> a[30005];
vector<pair<int, int>> Q[30005];
void init(int c, int t) {
	return ;
}
vector<int> perm(int n) {
	rep (i, 0, n - 1) a[i] = {0, 0}, Q[i].clear();
	int l = 0, r = n - 1;
	int x = query(l + 1, r), y = query(l, r - 1); bool bl;
	a[l] = {x, x}, a[r] = {y, y};
	if (x > y) l += 2, bl = 1;
	else r -= 2, bl = 0;
	while (l <= r) {
		int o = query(l, r);
		// cerr << x << ' ' << y << ' ' << l << ' ' << r << ' ' << bl << endl;
		if (bl == 1) {
			if (o < x) {
				a[l - 1] = {o, o}; x = o;
				if (o < y) l--, r -= 2, bl = 0;
				else l++;
			}
			else a[l - 1] = {x + 1, n - 1}, l++;
		} else {
			if (o < y) {
				a[r + 1] = {o, o}; y = o;
				if (o < x) r++, l += 2, bl = 1;
				else r--;
			}
			else a[r + 1] = {y + 1, n - 1}, r--;
		}
	}
	// rep (i, 0, n - 1) cerr << a[i].first << ' ' << a[i].second << '\n';
	vector<int> ans(n, -1);
	rep (i, 0, n - 1) Q[a[i].first].push_back({a[i].second, i});
	priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;
	rep (i, 0, n - 1) {
		for (auto to : Q[i]) pq.push(to);
		int x = pq.top().second; pq.pop();
		ans[x] = i;
	}
	// rep (i, 0, n - 1) cerr << ans[i] << ' '; cerr << '\n';
	return ans;
}
/*
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

*/