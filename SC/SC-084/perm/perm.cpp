#include "perm.h"
#define PII pair<int, int>

using namespace std;
vector <int> ans;
void init(int c, int t) {
	return;
}
PII Find_right(int l, int r, int n, int tar) {
	if (r == n - 1) return make_pair(-1, 0);
	int L = r + 1, R = n - 1;
	while (L < R) {
		int mid = (L + R) >> 1, v = query(l, mid);
		if (v > tar) R = mid;
		else L = mid + 1;
	}
	int val = query(l, R);
	if (L == n || val <= tar) return make_pair(-1, 0);
	return make_pair(R, val);
}
PII Find_left(int l, int r, int n, int tar) {
	if (l == 0) return make_pair(-1, 0);
	int L = 0, R = l - 1;
	while (L < R) {
		int mid = (L + R + 1) >> 1, v = query(mid, r);
		if (v > tar) L = mid;
		else R = mid - 1;
	}
	int val = query(L, r);
	if (R == -1 || val <= tar) return make_pair(-1, 0);
	return make_pair(L, val);
}

vector <int> perm(int n) {
	ans.resize(n, -1);
	int l, r;
	l = r = Find_right(0, -1, n, 0).first;
	ans[l] = 0;
	for (int i = 1; i < n; i += 0) {
		PII rig = Find_right(l, r, n, i);
		if (rig.second != 0) {
			ans[rig.first] = i++;
			for (int k = rig.first; k >= l; k--)
				if (ans[k] == -1) {
					if (i == rig.second) break;
					ans[k] = i++;
				}
			r = rig.first;
		} else {
			PII lef = Find_left(l, r, n, i);
			ans[lef.first] = i++;
			for (int k = lef.first; k <= r; k++)
				if (ans[k] == -1) {
					if (i == lef.second) break;
					ans[k] = i++;
				}
			l = lef.first;
		}
	}
	return ans;
}