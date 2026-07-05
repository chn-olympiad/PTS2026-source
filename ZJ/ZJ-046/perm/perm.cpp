#include <bits/stdc++.h>
#include "perm.h"
#define REP(i, l, r) for (int i = (l); i <= (r); i ++)
#define DEP(i, r, l) for (int i = (r); i >= (l); i --)
#define CUP(i, l, r) for (int i = (l); i < (r); i ++)
#define fi first
#define se second
#define pb emplace_back
#define mems(a, v) memset((a), (v), sizeof(a))
#define memc(a, b) memset((a), (b), sizeof(b))
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) (int)((x).size())
using namespace std;

void init(int c, int t) {}

vector<int> perm(int n) {
	vector<int> p(n), q(n), l(n), o(n); int t = 0;
	CUP(i, 0, n) {
		if (i < n) l[i] = query(i + 1, n - 1);
		if (!l[i]) { t = i; break; }
	}
	CUP(i, t + 1, n) l[i] = query(0, i - 1);
	DEP(i, t, 0) {
		if (i > 0 && l[i] == l[i - 1]) p[i] = -1;
		else p[i] = l[i], q[p[i]] = 1;
	}
	CUP(i, t + 1, n) {
		if (i < n - 1 && l[i] == l[i + 1]) p[i] = -1;
		else p[i] = l[i], q[p[i]] = 1;
	}
	CUP(i, 0, n) o[i] = i;
	sort(ALL(o), [&](int x, int y) {
		return l[x] > l[y];
	});
	int x = 0;
	DEP(i, n - 1, 0) {
		if (q[i]) continue;
		while (~p[o[x]]) x ++;
		assert(l[o[x]] < i);
		p[o[x]] = i, x ++;
	}
	return p;
}