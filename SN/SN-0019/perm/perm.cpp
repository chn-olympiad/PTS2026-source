#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int id, T;
map<pair<int, int>, int> b;

//
//int ton[100];
//int a[100] = {4, 2, 3, 5, 0, 1};
//int mex(int l, int r) {
//	for (int i = l; i <= r; i++) ton[a[i]] = 1;
//	for (int i = 0; i <= 6; i++) {
//		if (!ton[i]) {
//			for (int i = l; i <= r; i++) ton[a[i]] = 0;
//			return i;
//		}
//	}
//	return -1;
//}
//int query(int l, int r) {
//	return mex(l, r);
//}
//


void init(int c, int t) {
    id = c;
    T = t;
}


int q(int l, int r) {
	auto it = b.find({l, r});
	if (it != b.end()) return it->second;
	return b[{l, r}] = query(l - 1, r - 1);
}


std::vector<int> perm2(int n) {
	b.clear();
	// find the position of 0
	vector<int> ans(n + 1);
	
	int zero = 0;
	for (int i = 1 << 15; i; i >>= 1) {
		if (zero + i > n) continue;
		if (q(1, zero + i) == 0) zero += i;
	}
	zero++;
	
	int l = zero, r = zero, v = 1;
	vector<int> pos;
	
	while (v < n) {
		int x = r;
		// expand right
		for (int i = 1 << 15; i; i >>= 1) {
			if (x + i > n) continue;
			if (q(l, x + i) <= v) x += i;
		}
		x++;
		int nv;
		if (x == n + 1) goto left;
		 
		nv = q(l, x);
		ans[x] = v;
		for (int i = r + 1; i < x; i++) pos.push_back(i);
		for (int i = v + 1; i < nv; i++) {
			int p = pos.back();
			ans[p] = i;
			pos.pop_back();
		}
		r = x;
		v = nv;
		continue;
		
		// expand left
		left:
		x = l;
		for (int i = 1 << 15; i; i >>= 1) {
			if (x - i < 1) continue;
			if (q(x - i, r) <= v) x -= i;
		}
		x--;
		
		nv = q(x, r);
		ans[x] = v;
		for (int i = l - 1; i > x; i--) pos.push_back(i);
		for (int i = v + 1; i < nv; i++) {
			int p = pos.back();
			ans[p] = i;
			pos.pop_back();
		}
		l = x;
		v = nv;
	}
	ans.erase(ans.begin());
	return ans;
}


std::vector<int> perm(int n) {
	if (id == 13 || id == 14) return perm2(n);
	b.clear();
	// find the position of 0
	vector<int> ans(n + 1);
	
	int zero = 0;
	for (int i = 1 << 15; i; i >>= 1) {
		if (zero + i > n) continue;
		if (q(1, zero + i) == 0) zero += i;
	}
	zero++;
	if (zero <= 10 || zero >= n - 10) return perm2(n);
	
	int l = zero, r = zero, v = 1;
	vector<int> pos;
	
	while (v < n) {
		int x = r;
		// expand right
		if (r == n) goto left;
		if (q(l, n) <= v) goto left;
		while (x < n && q(l, x + 1) <= v) x++;
		x++;
		int nv;
		nv = q(l, x);
		ans[x] = v;
		for (int i = r + 1; i < x; i++) pos.push_back(i);
		for (int i = v + 1; i < nv; i++) {
			int p = pos.back();
			ans[p] = i;
			pos.pop_back();
		}
		r = x;
		v = nv;
		continue;
		
		// expand left
		left:
		x = l;
		while (x > 1 && q(x - 1, r) <= v) x--;
		x--;
		
		nv = q(x, r);
		ans[x] = v;
		for (int i = l - 1; i > x; i--) pos.push_back(i);
		for (int i = v + 1; i < nv; i++) {
			int p = pos.back();
			ans[p] = i;
			pos.pop_back();
		}
		l = x;
		v = nv;
	}
	ans.erase(ans.begin());
	return ans;
}

// C:/Dev/Dev-Cpp/MinGW64/bin/g++.exe grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
