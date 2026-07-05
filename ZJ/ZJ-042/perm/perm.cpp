#include "perm.h"
#include <bits/stdc++.h>
void init(int c, int t) {}

namespace {
	int ql[30720], qr[30720], res[30720];
}
std::vector<int> perm(int n) {
	if(n == 1)
		return std::vector<int> {0};
	for(int i = 0; i < n; i++)
		ql[i] = 998244353, qr[i] = -998244353;
	auto safeq = [&](int x, int y) -> int {
		if(x > y)
			return 0;
		return query(x, y);
	};
	int l = 0, r = n - 1, v = n - 1, vl = safeq(l + 1, r), vr = safeq(l, r - 1);
	while(true) {
		bool dir;
		if(vl == v + 1)
			l++, dir = 0;
		else if(vr == v + 1)
			r--, dir = 1;
		else if(vl > vr)
			ql[vl] = l, qr[vl] = r, l++, v = vl - 1, dir = 0;
		else
			ql[vr] = l, qr[vr] = r, r--, v = vr - 1, dir = 1;
		if(l == r) {
			ql[0] = qr[0] = l;
			break;
		}
		if(dir == 0)
			vl = safeq(l + 1, r);
		else
			vr = safeq(l, r - 1);
	}
	std::set<int> sp;
	for(int i = 0; i < n; i++)
		res[i] = -1, sp.insert(i);
	int nl = ql[0], nr = qr[0];
	res[nl] = 0, sp.erase(nl);
	for(int i = 1; i < n; i++) {
		ql[i] = std::min(ql[i], nl),
		qr[i] = std::max(qr[i], nr);
		if(ql[i] == nl && qr[i] == nr) {
			int u = *sp.lower_bound(nl);
			res[u] = i, sp.erase(u);
		} else if(ql[i] != nl)
			res[ql[i]] = i, nl = ql[i], sp.erase(nl);
		else
			res[qr[i]] = i, nr = qr[i], sp.erase(nr);
	}
	return std::vector<int>(res, res + n);
}
