#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	vector<int> mn(n), mx(n), ans(n), nxt(n);
	for (int i = 0; i < n; ++i) nxt[i] = i;
	function<int(int)> getnxt = [&](int x) -> int {
		return nxt[x] == x? x : nxt[x] = getnxt(nxt[x]);
	};
	int tmp = n - 1;
	for (int i = 0; i < n; ++i) mn[i] = 0;
	for (int i = 1; i < n; ++i) {
		int mex = query(i, n - 1);
		if (mex == 0) {
			tmp = i;
			break;
		}
		mn[mex - 1] = i;
	}
	for (int i = 0; i < n; ++i) mx[i] = n - 1;
	mn[0] = mx[0] = tmp - 1;
	for (int i = n - 2; i >= tmp; --i) {
		int mex = query(0, i);
		if (mex == 0) break;
		mx[mex - 1] = i;
	}
	for (int i = n - 2; i >= 0; --i) {
		mn[i] = max(mn[i], mn[i + 1]);
		mx[i] = min(mx[i], mx[i + 1]);
	}
	nxt[tmp - 1] = tmp;
	for (int i = 1; i < n; ++i) {
		int pos;
		if (mn[i] != mn[i - 1]) pos = mn[i];
		else if (mx[i] != mx[i - 1]) pos = mx[i];
		else pos = getnxt(mn[i]);
		ans[pos] = i;
		nxt[pos] = pos + 1;
	}
	// for (int i = 0; i < n; ++i)
	// 	cout << ans[i] << " ";
	// cout << endl;
	// for (int i = 0; i < n; ++i)
	// 	cout << mn[i] << " ";
	// cout << endl;
	// for (int i = 0; i < n; ++i)
	// 	cout << mx[i] << " ";
	// cout << endl;
	return ans;
}
