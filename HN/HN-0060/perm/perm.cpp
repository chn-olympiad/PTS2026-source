#include "perm.h"
#include <vector>
#include <iostream>

using namespace std;

const int kN = 3e4 + 1;

int C, T, a[kN], v[kN];

void init(int c, int t) {
	return C = c, T = t, void();
}
vector<int> perm(int n) {
	vector<int> ans(n);
	int p = n - 2;
	for (; p >= 0; p--) {
		a[p + 1] = query(0, p), v[a[p + 1]] = 1;
		if (a[p + 1] == 0)
			break;
	}
	for (int i = 1; i <= p + 1; i++)
		a[i - 1] = query(i, n - 1), v[a[i - 1]] = 1;
	ans[0] = a[0], ans[n - 1] = a[n - 1];
	for (int l = 1, r = n - 2, j = n - 1; l <= p || r > p;) {
		if (ans[l - 1] > ans[r + 1]) {
			if (a[l] != a[l - 1]) {
				ans[l] = a[l], l++;
				continue;
			}
			for (; v[j]; j--);
			ans[l++] = j, v[j] = 1;
		} else {
			if (a[r] != a[r + 1]) {
				ans[r] = a[r], r--;
				continue;
			}
			for (; v[j]; j--);
			ans[r--] = j, v[j] = 1;
		}
	}
	fill(v, v + n, 0), fill(a, a + n, 0);
	return ans;
}