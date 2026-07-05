#include "perm.h"
#include <vector>
#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>

void init(int c, int t) {
    return ;
}

std::vector<int> perm(int n) {
	std::vector < int > ans(n, -1), t(n, -1);
	int lst = n, cur;
	for (int i = n - 2; ~i; i--) {
		cur = query(0, i);
		if (lst != cur) t[cur] = i + 1;
		lst = cur;
		if (cur == 0) break;
	}
	if (t[0] == -1) t[0] = 0;
	lst = n;
	for (int i = 1; i <= t[0]; i++) {
		cur = query(i, n - 1);
		if (lst != cur) t[cur] = i - 1;
		lst = cur;
		if(cur == 0) break;
	}
	int curl = t[0] - 1, curr = t[0] + 1, L = t[0], R = t[0];
	for (int i = 0; i < n; i++) {
		if (t[i] == -1) {
			while (curl >= 0 && ans[curl] != -1) curl--;
			while (curr < n && ans[curr] != -1) curr++;
			if (curl >= L) ans[curl--] = i;	
			else if (curr <= R) ans[curr++] = i;
		} else {
			ans[t[i]] = i;
			L = std::min(L, t[i]);
			R = std::max(R, t[i]);
		}
	}
	return ans;
}
