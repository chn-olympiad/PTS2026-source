#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

typedef long long LL;

const int N = 30010;

int C;
int a[N];
int p[N], lp[N], rp[N];
set<int> ls, rs;

void init(int c, int t) { C = c; }

int ask1(int x) {
	if(p[x] == -1) p[x] = query(0, x);
	return p[x];
}

int Query(int l, int r) {
	if(l > r) swap(l, r);
	return query(l, r);
}

int ask(int x, int y) { // L < 0, R > 0
	if(y == 0) return ask1(x < 0 ? -x : x);
	if(x > 0) {
		if(rp[y] == -1) {
			rs.insert(y);
			rp[y] = Query(x, y);
		}
		return rp[y];
	}
	if(lp[y] == -1) {
		ls.insert(y);
		lp[y] = Query(-x, y);
	}
	return lp[y];
}

void del(int op) {
	if(op > 0) {
		for(int x : rs) rp[x] = -1;
		rs.clear();
	} else {
		for(int x : ls) lp[x] = -1;
		ls.clear();
	}
}

vector<int> perm(int n) {
	vector<int> ans;
	for(int i = 0; i <= n; ++ i)
		p[i] = lp[i] = rp[i] = -1;
	ls.clear(); rs.clear();
	int L = 0, R = n - 1;
	while(L < R) {
		int Mid = (L + R) >> 1;
		if(ask1(Mid) > 0) R = Mid;
		else L = Mid + 1;
	}
	R = L; a[L] = 0;
	queue<int> q;
	for(int i = 1, val; i < n; i = val) {
		if(ask1(R) == i) { // 当前这个数在右边 
			int j = R;
			for(int k = 15; k >= 0; -- k) {
				if(j + (1 << k) >= n) continue;
				val = ask(-L, j + (1 << k));
				if(val <= i) j += (1 << k);
			}
			val = ask(-L, j + 1);
			for(int k = R + 1; k <= j; ++ k) q.push(k);
			++ j; a[j] = i; del(1); R = j;
		} else { // 左 
			int j = L;
			for(int k = 15; k >= 0; -- k) {
				if(j - (1 << k) < 0) continue;
				val = ask(R, j - (1 << k));
				if(val <= i) j -= (1 << k);
			}
			val = ask(R, j - 1);
			for(int k = j; k < L; ++ k) q.push(k);
			-- j; a[j] = i; del(0); L = j;
		}
		for(int k = i + 1; k < val; ++ k) {
			a[q.front()] = k;
			q.pop();
		}
	}
	for(int i = 0; i < n; ++ i)
		ans.push_back(a[i]);
	return ans;
}
