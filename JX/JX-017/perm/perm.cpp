#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
bool flA = 0;
void init(int c, int t) {
	return;
}
unordered_map <int, int > s;
int n;
inline int Query(int l, int r) {
	if (l == 0 && r == n - 1) return n;
	if (s.count(l * 30000 + r)) return s[l * 30000 + r];
	else return s[l * 30000 + r] = query(l, r);
}
const int N = 3e4 + 5;
int stk[N], top;
struct Node { int pos, v; } p[N]; int cnt;
std::vector<int> perm(int n) {
	::n = n;
	vector <int> ans(n); top = cnt = 0;
	int l = 0, r = n - 1, zer = -1, w = 0;
	for (int i = n - 1; i >= 0; -- i) if (Query(0, i) != 0) zer = i; else break;
	assert(zer != -1); ans[zer] = 0;
	int L = zer, R = zer, lst = 1;
	for (int j = zer + 1; j < n; ++ j) if (Query(0, j) != Query(0, j - 1)) {
		p[++ cnt] = (Node) { j, Query(0, j - 1)};
	}
	for (int j = zer - 1; j >= 0; -- j) if (Query(j, n - 1) != Query(j + 1, n - 1)) p[++ cnt] = (Node) { j, Query(j + 1, n - 1)};
	sort(p + 1, p + cnt + 1, [](Node &u, Node &v) { return u.v < v.v;});
	for (int i = 1; i <= cnt; ++ i) {
		ans[p[i].pos] = p[i].v;
		if (L > p[i].pos) while (-- L > p[i].pos) stk[++ top] = L;
		if (R < p[i].pos) while (++ R < p[i].pos) stk[++ top] = R;
		for (int j = lst + 1; j < (i == cnt ? n : p[i + 1].v); ++ j) ans[stk[top --]] = j;
		lst = p[i + 1].v;
	}
	s.clear();
	return ans;
}