#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

#define x first
#define y second
#define vec vector
#define all(x) (x).begin(), (x).end()
#define ll long long
#define pb push_back
#define eb emplace_back

map<pair<int, int>, int> Qry;

int Q(int l, int r) {
	if (Qry.count({l, r})) return Qry[{l, r}];
	else return Qry[{l, r}] = query(l, r);	
}

int i0, C;
 
void init(int c, int t) {
	C = c; return ;
}	

int find0(int l, int r) {
	if (l == r) return l;
	int mid = (l + r) >> 1;
	int x = Q(l, mid);
	if (x > 0) 
		return find0(l, mid);
	else 
		return find0(mid + 1, r);
}

vec<int> perm(int n) { // 调用次数是 log2 n + n - eps. 
	Qry.clear();
	if (C >= 9 && C <= 10) 
		i0 = 0;
	else {
		i0 = find0(0, n - 1);
	}
	vec<int> ans(n, 0), L(n, i0), R(n, i0);
	set<int> remb, rema;
	for (int i = 1; i < n; ++i) remb.insert(i);
	
	auto Lrep = [&](int now, int pos) {
		for (int i = i0 + 1; i < n; ++i) {
			int x = Q(pos, i);
			if (x > now) {
				ans[i] = now; remb.erase(now);
				R[now] = i, now = x;
			} 
		}
		return now;
	};
	auto Rrep = [&](int now, int pos) {
		for (int i = i0 - 1; i >= 0; --i) {
			int x = Q(i, pos);
			if (x > now) {
				ans[i] = now; remb.erase(now);
				L[now] = i, now = x;
			} 
		}
		return now;	
	};
	if (i0 == 0) {
		Lrep(1, i0);
	} else if (i0 == n - 1){
		Rrep(1, i0);
	} else {
		int x = Q(i0, n - 1), now;
		if (x > 1) {
			now = Lrep(1, i0);
			Rrep(now, n - 1);
		} else {
			now = Rrep(1, i0);
			Lrep(now, 0);
		}
	}
	for (int i = 0; i < n; ++i) {
		if (!ans[i] && i != i0) {
			rema.insert(i);
		}
	}
	for (int i = 1; i < n; ++i) {
		auto it = *remb.begin();
		L[i] = min(L[i], L[i - 1]);
		R[i] = max(R[i], R[i - 1]);
		if (i != it) continue;
		int lx = L[it - 1], rx = R[it - 1];
		int x = Q(lx, rx);
		if (x > it) {
			auto p = rema.lower_bound(lx);
			ans[*p] = it; rema.erase(p); 
		} else {
			int x = Q(0, rx), l, r, p;
			if (x > it) {
				l = 0, r = lx - 1, p = 0;
				while (l <= r) {
					int mid = (l + r) >> 1;
					int x = Q(mid, rx);
					if (x > it) {
						l = mid + 1, p = mid;
					} else {
						r = mid - 1;
					}
				}
				ans[p] = it; rema.erase(p);
			} else {
				l = rx + 1, r = n - 1, p = 0;
				while (l <= r) {
					int mid = (l + r) >> 1;
					int x = Q(lx, mid);
					if (x > it) {
						r = mid - 1, p = mid;
					} else {
						l = mid + 1;
					}
				}	
				ans[p] = it; rema.erase(p);
			}
			L[it] = min(L[it], p);
			R[it] = max(R[it], p);
		}
		remb.erase(remb.begin());
	}
	return ans;
} // g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
