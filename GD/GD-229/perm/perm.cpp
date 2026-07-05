#include<bits/stdc++.h>
#include "perm.h"
#define N 30050
using namespace std;
int n, m, i, j, k, x, y, l, r, mid, L, R, a[N], ans[N];
vector<int> res;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	memset(ans, -1, sizeof(ans));
	l = 0, r = n-1;
	while (l < r) {
		mid = l+r>>1;
		if (query(l, mid) > 0) r = mid;
		else l = mid+1;
	}
	ans[l] = 0, L = R = x = y = l;
	for (i=1; i<n; i++) {
		if (query(L, R) > i) {
			while (x > L && ~ans[x]) x--;
			if (x > L) ans[x] = i;
			else {
				while (y < R && ~ans[y]) y++;
				ans[y] = i;
			}
			continue;
		}
		if (query(0, R) > i) {
			l = 0, r = L-1;
			while (l < r) {
				mid = l+r+1>>1;
				if (query(mid, R) > i) l = mid;
				else r = mid-1;
			}
			L = l;
		}
		else {
			l = R+1, r = n-1;
			while (l < r) {
				mid = l+r>>1;
				if (query(L, mid) > i) r = mid;
				else l = mid+1;
			}
			R = l;
		}
		ans[l] = i;
	}
	res.clear();
	for (i=0; i<n; i++) res.push_back(ans[i]);
    return res;
}
