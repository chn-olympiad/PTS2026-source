#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C, T;
void init(int c, int t) {
	C = c, T = t;
}
map<pair<int, int>, int> q;
int qry(const int l, const int r) {
	if(q.find({l, r}) != q.end()) return q[{l, r}];
	return q[{l, r}] = query(l, r);
}
vector<int> perm(int n) {
	q.clear();
	vector<int> a(n);
	int ll = 0, rr = n - 1;
	while(ll < rr) {
		const int mid = (ll + rr) >> 1;
		qry(ll, mid) ? rr = mid : ll = mid + 1;
	}
	rr = ll, a[ll] = 0;
	set<int> q;
	int p = 1, chk = (ll ? qry(0, rr) : qry(ll, n - 1));
	bool dir = !ll;
	while(p < n) {
		int qp = p;
		if(chk == p) {
			chk = (dir ? qry(0, rr) : qry(ll, n - 1));
			dir = !dir;
		}
		if(dir) {
			while(qp == p) ++rr, q.insert(rr), qp = qry(ll, rr);
			a[rr] = p, q.erase(rr);
		}
		else {
			while(qp == p) --ll, q.insert(ll), qp = qry(ll, rr);
			a[ll] = p, q.erase(ll);
		}
		while(++p < qp) a[*q.begin()] = p, q.erase(q.begin());
	}
	return a;
}
