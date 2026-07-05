#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

// Luogu System32

#define For(i, a, b) for (auto i = (a); i <= (b); i++)
#define Rof(i, a, b) for (auto i = (a); i >= (b); i--)
#define sr cin
#define sw cout
#define endl '\n'
using i64 = long long;

int a[30010], b[30010];
int l[30010], r[30010];

struct node {
	int l, r, id;
};

bool cmp(node a, node b) { return (a.r - a.l) < (b.r - b.l); }

void init(int c, int t) { return; }

vector<int> perm(int n) {
	memset(a, -1, sizeof(a));
	memset(b, -1, sizeof(b));
	memset(l, 0xcf, sizeof(l));
	memset(r, 0x3f, sizeof(r));
	int fl = -1;
	b[0] = n;
	a[0] = 0;
	For(i, 1, n - 1) {
		b[i] = query(i, n - 1);
		a[i] = 0;
		if (b[i] == 0) {
			fl = i - 1;
			break;
		}
	}
	a[n - 1] = n;
	For(i, fl + 1, n - 1) b[i] = 0;
	if (fl == -1) fl = n - 1;
	For(i, fl, n - 2) a[i] = query(0, i);
	// For(i, 0, n - 1) sw << a[i] << " ";
	// sw << endl;
	// For(i, 0, n - 1) sw << b[i] << " ";
	// sw << endl;
	For(i, 0, a[1] - 1) {
		l[i] = r[i] = 0;
	}
	For(i, 0, b[n - 1] - 1) {
		l[i] = r[i] = 0;
	}
	For(i, 1, n - 1) {
		l[a[i]] = max(l[a[i]], i + 1);
		For(j, a[i - 1], a[i] - 1) {
			r[j] = min(r[j], i);
		}
	}
	Rof(i, n - 2, 0) {
		r[b[i]] = min(r[b[i]], i - 1);
		For(j, b[i + 1], b[i] - 1) {
			l[j] = max(l[j], i);
		}
	}
	// For(i, 0, n - 1) sw << l[i] << " ";
	// sw << endl;
	// For(i, 0, n - 1) sw << r[i] << " ";
	// sw << endl;
	vector<node> q;
	For(i, 0, n - 1) q.push_back({l[i], r[i], i});
	sort(q.begin(), q.end(), cmp);
	set<int> s;
	For(i, 0, n - 1) s.insert(i);
	vector<int> ans(n);
	For(i, 0, n - 1) {
		auto it = s.lower_bound(q[i].l);
		ans[*it] = q[i].id;
		s.erase(it);
	}
	return ans;
	// For(i, 0, n - 1) if (query(0, i) != 0) {
	// 	a[0] = i;
	// 	b[i] = 0;
	// 	break;
	// }
	// int l = a[0], r = a[0];
	// For(i, 1, n - 1) {
	// 	int pos = -1, val = -1;
	// 	For(j, r + 1, n - 1) {
	// 		int tmp = query(l, j) - 1;
	// 		if (tmp >= i) {
	// 			a[i] = j;
	// 			b[j] = i;
	// 			pos = j;
	// 			val = tmp;
	// 			break;
	// 		}
	// 	}
	// 	if (pos != -1) {
	// 		r = pos;
	// 		int k = l;
	// 		For(j, i + 1, val) {
	// 			while (b[k] != -1) k++;
	// 			a[j] = k;
	// 			b[k] = j;
	// 		}
	// 		i = val;
	// 		continue;
	// 	}
	// 	Rof(j, l - 1, 0) {
	// 		int tmp = query(j, r) - 1;
	// 		if (tmp >= i) {
	// 			a[i] = j;
	// 			b[j] = i;
	// 			pos = j;
	// 			val = tmp;
	// 			break;
	// 		}
	// 	}
	// 	if (pos != -1) {
	// 		l = pos;
	// 		int k = l;
	// 		For(j, i + 1, val) {
	// 			while (b[k] != -1) k++;
	// 			a[j] = k;
	// 			b[k] = j;
	// 		}
	// 		i = val;
	// 		continue;
	// 	}
	// }
	// vector<int> ans;
	// For(i, 0, n - 1) ans.push_back(b[i]);
	// return ans;
}