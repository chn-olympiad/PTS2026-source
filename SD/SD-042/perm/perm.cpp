#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

map <pair <int, int>, int> rec;
int Query(int l, int r) {
	if (rec.find(make_pair(l, r)) != rec.end())
		return rec[{l, r}];
	int res = query(l, r);
	rec[{l, r}] = res;
	return res;
}

std::vector<int> perm(int n) {
	rec.clear();
	vector <pair <int, int>> pos(n, make_pair(-1, -1));
	
	// find 0
	int l = 0, r = n - 1;
	while (l <= r) {
		const int mid = (l + r) >> 1;
//		debug(" search [%d, %d], mid = %d, Query = %d\n", l, r, mid, Query(1, mid));
		if (Query(0, mid) == 0) l = mid + 1;
		else pos[0] = {mid, mid}, r = mid - 1;
	}
	
//	debug(" find 0 = %d\n", pos[0].first);
	
	int L = pos[0].first, R = pos[0].second;
	for (int t = 1; t < n; t++) if (pos[t].first == -1) {
//		debug(" t = %d\n", t);
//		debug(" Query(1, %d) = %d\n", R, Query(0, R));
		if (L != 0 && Query(0, R) > t) {
//			debug(" choose left\n");
			while (L && Query(L - 1, R) <= t) -- L;
			-- L;
			pos[t] = {L, L};
			for (int i = t + 1; i < Query(L, R); i++)
				pos[i] = {L + 1, R};
		} else {
//			debug(" choose right\n");
			while (R + 1 < n && Query(L, R + 1) <= t) ++ R;
			++ R;
//			debug(" L = %d, R = %d\n", L, R);
			pos[t] = {R, R};
			for (int i = t + 1; i < Query(L, R); i++)
				pos[i] = {L, R - 1};
		}
	}
	
	
	set <int> rem;
	for (int i = 0; i < n; i++)
		rem.insert(i);
	vector <int> res(n, -1);
	for (int t = 0; t < n; t++) {
		auto it = rem.lower_bound(pos[t].first);
		res[*it] = t;
		rem.erase(it);
	}
//	for (int i = 0; i < n; i++)
//		debug(" pos[%d] = [%d, %d]\n", i, pos[i].first, pos[i].second);
//	debug("res[] = ");
//	for (int i = 0; i < n; i++)
//		debug("%d ", res[i]);
//	debug("\n");
//	for (auto i : rec) {
//		pair <int, int> P = i.first;
//		debug("(%d, %d)\n", P.first, P.second);
//	}
	return res;
}
