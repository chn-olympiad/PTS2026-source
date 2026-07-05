#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 1e5 + 5;
int a[N];
int l = 0, r = 0;
void init(int c, int t) {
	return;
}
vector<int> perm(int n) {
	int res = 0, num = 0, ma = 0;
	l = 0, r = 0;
	bool f = false;
	for (int i = 0; i <= n; i++) a[i] = 0;
	for (int i = 0; i < n; i++) {
		query(i, i);
		cin >> res;
		if (res == 1) {
			l = i;
			r = i;
			break;
		}
	}
	while (r - l < n) {
		if (l > 0) {
			query(l - 1, r);
			cin >> res;
			if (r - l + 2 == res) {
				a[l - 1] = res - 1;
				l--;
			} else {
				a[r + 1] = r - l + 2 - 1;
				r++;
			}
		} else {
			a[r + 1] = r - l + 2 - 1;
			r++;
		}
	}
	vector<int> ans;
	for (int i = 0; i < n; i++) {
		ans.push_back(a[i]);
	}
	return ans;	
}
