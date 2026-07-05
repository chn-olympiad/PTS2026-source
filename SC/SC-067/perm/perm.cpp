#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {}

std::vector <int> perm(int n) {
	std::vector <int> pre(n), suf(n);
	
	int aaa = n - 1;
	for (int i = 0; i < n - 1; i ++) {
		pre[i] = query(i + 1, n - 1);
		if (pre[i] == 0) {
			aaa = i;
			break;
		}
	}
	for (int i = n - 1; i > aaa; i --) {
		suf[i] = query(0, i - 1);
		if (suf[i] == 0) {
			break;
		}
	}
	
	std::vector <int> p(n, -1), used(n);
	for (int i = 0; i < n - 1; i ++) {
		if (i == 0 || pre[i] != pre[i - 1]) {
			p[i] = pre[i];
			used[p[i]] = 1;
		}
	}
	for (int i = n - 1; i >= 1; i --) {
		if (i == n - 1 || suf[i] != suf[i + 1]) {
			p[i] = suf[i];
			used[p[i]] = 1;
		}
	}
	
	std::set <int> rest;
	for (int i = 0; i < n; i ++) {
		if (!used[i]) {
			rest.insert(i);
		}
	}
	
	int pos;
	for (int i = 0; i < n; i ++) {
		if (p[i] == 0) {
			pos = i;
			break;
		}
	}
	
	int lst = pos;
	for (int i = pos - 1; i >= 0; i --) {
		if (p[i] != -1) {
			for (int j = i + 1; j < lst; j ++) {
				auto it = rest.lower_bound(p[i]);
				p[j] = *it;
				rest.erase(it);
			}
			lst = i;
		}
	}
	lst = pos;
	for (int i = pos + 1; i < n; i ++) {
		if (p[i] != -1) {
			for (int j = lst + 1; j < i; j ++) {
				auto it = rest.lower_bound(p[i]);
				p[j] = *it;
				rest.erase(it);
			}
			lst = i;
		}
	}
	return p;
}