#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int C = 0;
void init(int c, int t) {
	C = c;
	return;
}
vector<int> perm(int n) {
	int l = 0, r = n - 1, mid, pos = -1;
	if (C >= 9 && C <= 10) pos = 0;
	else {
		while (l <= r) {
			mid = (l + r) / 2;
			if (query(0, mid) > 0) pos = mid, r = mid - 1;
			else l = mid + 1;
		}	
	}
	if (C >= 11 && C <= 12) {
		vector<int> ans(n);
		int L = pos, R = pos;
		for (int i = 1; i < n; i++) {
			if (L == 0 || query(L - 1, R) == i) ans[++R] = i;
			else ans[--L] = i;
		}
		return ans;
	}
	int L = pos, R = pos, pl = pos, num = 1;
	vector<vector<int>> vec;
	vector<int> ans(n, 0);
	vector<int> p;
	while (num < n) {
		if (!(C >= 9 && C <= 10) && query(pl, n - 1) == num) {
			while (true) {
				L--; p.push_back(L);
				int res = query(L, R);
				if (res == num) continue;
				ans[L] = num; p.pop_back();
				for (int i = num + 1; i < res; i++)
					ans[p.back()] = i, p.pop_back();
				num = res, pl = L;
				break;
			}
		}
		else {
			while (true) {
				R++; p.push_back(R);
				int res = query(L, R);
				if (res == num) continue;
				ans[R] = num; p.pop_back();
				for (int i = num + 1; i < res; i++)
					ans[p.back()] = i, p.pop_back();
				num = res;
				break;
			}
		}
	}
	return ans;
}
// THE END?
