#include <bits/stdc++.h>
#include "perm.h" 
using namespace std;
using i64 = long long;

void init(int c, int t) {
	
}

vector<int> perm(int n) {
	vector<int> mex(n);
	mex[0] = mex[n - 1] = n;
	int pos = -1, flg = 0;
	for (int i = 1; i + 1 < n; i ++) {
		if (!flg) mex[i] = query(i, n - 1);
		else mex[i] = query(0, i);
		if (!mex[i]) flg = 1, mex[i] = query(0, i), pos = i - 1;
	}
	
	if (!~pos) {
		if (query(n - 1, n - 1) == 0) pos = n - 2;
		else pos = n - 1, mex[n - 1] = 1;
	}
	
	vector<int> p(n, -1);
	p[pos] = 0;
	for (int i = pos - 1; i >= 0; i --)
		if (mex[i] > mex[i + 1])
			p[i] = mex[i + 1];
	
	mex[pos] = query(0, pos);	
	for (int i = pos + 1; i < n; i ++)
		if (mex[i] > mex[i - 1])
			p[i] = mex[i - 1];
	
	vector<int> q(n, -1);
	for (int i = 0; i < n; i ++)
		if (~p[i]) q[p[i]] = i;
		
	int l = pos, r = pos, smex = 1;
	deque<int> rest;
	for (int i = 1; i < n; i ++)
		if (~q[i]) {
			if (i > smex) {
				while (smex < i) {
					assert(rest.size());
					p[rest.front()] = smex;
					smex ++, rest.pop_front();
				}
				smex ++;
			} else smex ++;
			if (q[i] > r) {
				while (r + 1 <= q[i]) {
					++ r;
					if (!~p[r]) rest.push_back(r);
				}
			} if (q[i] < l) {
				while (l - 1 >= q[i]) {
					-- l;
					if (!~p[l]) rest.push_front(l);
				}
			}
		}
	
	while (smex < n) {
		assert(rest.size());
		p[rest.front()] = smex;
		smex ++, rest.pop_front();
	}
	
	return p;
}
