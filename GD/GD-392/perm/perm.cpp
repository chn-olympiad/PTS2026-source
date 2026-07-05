#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
bool case9and10, case11and12;
void init(int c, int t) {
	if (c == 9 || c == 10)
		case9and10 = 1;;
	if (c == 11 || c == 12)
		case11and12 = 1;
	return;
}
bool vis[30000];
int find(int l, int r) {
	if (l == r) return l;
	int mid = l + r >> 1;
	if (query(l, mid)) return find(l, mid);
	return find(mid + 1, r);
}
vector <int> perm(int n) {
	vector <int> res(n);
	int p0 = case9and10 ? 0 : find(0, n - 1);
	int lst = query(p0, n - 1), pos = p0;
	for (int i = p0 - 1; ; i = max(i - 2, 1)) {
		if (i <= 0) break;
		int now = query(i, n - 1);
		if (now != lst)
			if (pos - i == 1)
				res[i] = lst, vis[lst] = 1, lst = now;
			else {
				int mid = query(i + 1, n - 1);
				if (mid != lst) res[i + 1] = lst, vis[lst] = 1, lst = mid;
				if (now != lst) res[i] = lst, vis[lst] = 1, lst = now;
			}
		pos = i;
		if (i == 1) break;
	}
	if (p0) res[0] = lst, vis[lst] = 1;
	if (case11and12) {
		int now = 1;
		for (int i = p0 + 1; i < n; i++) {
			while (vis[now]) ++now;
			res[i] = now, vis[now] = 1;
		}
		for (int i = 0; i < n; i++) vis[i] = 0;
		return res;
	}
	lst = query(0, p0), pos = p0;
	for (int i = p0 + 1; ; i = min(i + 2, n - 2)) {
		if (i >= n - 1) break;
		int now = query(0, i);
		if (now != lst)
			if (i - pos == 1)
				res[i] = lst, vis[lst] = 1, lst = now;
			else {
				int mid = query(0, i - 1);
				if (mid != lst) res[i - 1] = lst, vis[lst] = 1, lst = mid;
				if (now != lst) res[i] = lst, vis[lst] = 1, lst = now;
			}
		pos = i;
		if (i == n - 2) break;
	}
	if (p0 < n - 1) res[n - 1] = lst, vis[lst] = 1;
	int l = p0 - 1, r = p0 + 1, nxtl = l, nxtr = r, now = 1;
	while (now < n) {
		if (vis[now]) {++now; continue;}
		while (~l && res[l]) --l;
		while (r < n && res[r]) ++r;
		if (l <= nxtl) {nxtl = l; while (nxtl >= 0 && !res[nxtl]) --nxtl;}
		if (r >= nxtr) {nxtr = r; while (nxtr < n && !res[nxtr]) ++nxtr;}
		if (~l && now > res[nxtl]) res[l] = now; else res[r] = now; ++now;
	}
	for (int i = 1; i < n; i++) vis[i] = 0;
	return res;
}
