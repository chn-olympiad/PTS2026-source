#include "perm.h"
#include <set>
const int N = 3e4 + 5;
int a[N], op;
std::set<int> S;
void init(int c, int T) {op = c;}
int Query(int l, int r) {return query(l - 1, r - 1);}
int Find1(int l, int r, int x, int p, int &val) {
	if (l > r) return -1;
	int now = Query(l, p);
	if (now <= x) return -1; val = now;
	for (int i = r; i > l; i--) {
		now = Query(i, p);
		if (now > x) {val = now; return i;}
	}
	return l;
}
int Find2(int l, int r, int x, int p, int &val) {
	if (l > r) return -1;
	for (int i = l; i <= r; i++) {
		int now = Query(p, i);
		if (now > x) {val = now; return i;}
	}
	return -1;
}
std::vector<int> perm(int n) {
	int l = 0, r = 0, val = 1; S.clear();
	for (int i = 1; i <= n; i++) a[i] = -1;
	if (op == 9 || op == 10) {l = r = 1, a[1] = 0;}
	else {
		l = 1, r = n;
		while (l < r) {
			int mid = (l + r) >> 1;
			if (Query(l, mid) > 0) r = mid;
			else l = mid + 1;
		}
		a[l] = 0;
	}
	for (int i = 1; i <= n; i++) if (i != l) S.insert(i);
	for (int i = 1; i < n; i++) {
		if (val > i) {
			auto it = S.lower_bound(l);
			a[(*it)] = i, S.erase(it); continue;
		}
		int x = Find1(1, l - 1, i, r, val);
		if (x != -1) a[x] = i, l = x;
		else x = Find2(r + 1, n, i, l, val), a[x] = i, r = x;
		S.erase(x);
	}
	std::vector<int> ans; ans.clear();
	for (int i = 1; i <= n; i++) ans.push_back(a[i]);
	return ans;
}