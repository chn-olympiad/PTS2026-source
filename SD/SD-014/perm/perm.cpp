#include <bits/stdc++.h>
#include "perm.h"

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

void init(int c, int t) {
	
}
std::vector<int> perm(int n) {
	std::vector<int> suf(n), pre(n);
	int pos;
	for (pos = n - 2; pos >= 0; pos --) {
		suf[pos + 1] = query(0, pos);
		if (suf[pos + 1] == 0) {
			break;
		}
	}
	for (; pos >= 0; pos --) {
		pre[pos] = query(pos + 1, n - 1);
	}
	
	std::vector<bool> used(n);
	std::vector<int> p(n, -1);
	int mid = 0;
	while (pre[mid]) {
		++ mid;
	}
	
	for (int i = 0; i <= mid; i ++) {
		if (i == 0 || pre[i] != pre[i - 1]) {
			p[i] = pre[i];
			used[p[i]] = true;
		}
	}
	for (int i = n - 1; i >= mid; i --) {
		if (i == n - 1 || suf[i] != suf[i + 1]) {
			p[i] = suf[i];
			used[p[i]] = true;
		}
	}
	
	int l = 0, r = n - 1;
	for (int i = n - 1; i >= 0; i --) {
		if (used[i] == false) {
			while (l <= mid && p[l] != -1) {
				++ l;
			}
			while (r >= mid && p[r] != -1) {
				-- r;
			}
			if (l <= mid && r >= mid) {
				if (pre[l] <= i && suf[r] <= i) {
					if (pre[l] > suf[r]) {
						p[l] = i;
					} else {
						p[r] = i;
					}
				} else if (pre[l] <= i) {
					p[l] = i;
				} else if (suf[r] <= i) {
					p[r] = i;
				} else {
//					assert(0);
				}
			} else if (l <= mid) {
//				assert(pre[l] <= i);
				p[l] = i;
			} else if (r >= mid) {
//				assert(suf[r] <= i);
				p[r] = i;
			} else {
//				assert(0);
			}
		}
	}
	
	return p;
}
