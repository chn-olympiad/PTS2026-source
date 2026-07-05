#include <bits/stdc++.h>
#include "perm.h"
#define Maxn 30005

using namespace std;

int subtask;
int a[Maxn], vis[Maxn], x;
int pre[Maxn], suf[Maxn];
int L, R, MID, l, r;
int tr[Maxn], trres = 0;
vector<int> res;

void init(int c, int t) {
	subtask = c;
    return;
}

vector<int> perm(int n) {
	l = r = L = R = MID = x = 0;
	for (int i = 0; i <= n; i ++) {
		pre[i] = suf[i] = a[i] = -1;
		vis[i] = tr[i] = 0;
	}
	
	if (9 <= subtask && subtask <= 10) {
		a[0] = 0, vis[0] = 1;
		for (int i = 1; i < n; i ++) {
			pre[i] = query(0, i);
		}
		
		x = 0;
		for (int i = 1; i < n; i ++) {
			if (i < pre[x]) { continue; }
			L = x, R = n - 1;
			while (L <= R) {
				MID = (L + R) >> 1;
				if (pre[MID] == i) { x = MID + 1, L = MID + 1; }
				else { R = MID - 1; }
			} a[x] = i, vis[i] = 1;
		}
		
		x = 0;
		while (vis[x]) { x ++; }
		for (int i = 1; i < n; i ++) {
			if (a[i] == -1) {
				a[i] = x, vis[x] = 1;
				while (vis[x]) { x ++; }
			}
		}
		
		vector<int>().swap(res);
		for (int i = 0; i < n; i ++) {
			res.push_back(a[i]);
		} return res;
	} else if (11 <= subtask && subtask <= 12) {
		suf[0] = pre[n - 1] = n;
		for (int i = n - 2; i >= 0; i --) {
			a[i + 1] = pre[i] = query(0, i);
			if (pre[i] == 0) { x = i + 1; break; }
		} for (int i = 1; i <= x; i ++) {
			a[i - 1] = suf[i] = query(i, n - 1);
		}
		
		vector<int>().swap(res);
		for (int i = 0; i < n; i ++) {
			res.push_back(a[i]);
		} return res;
	}
	
	pre[n - 1] = suf[0] = n;
	for (int i = n - 2; i >= 0; i --) {
		pre[i] = query(0, i);
		if (pre[i] == 0) { x = i + 1; break; }
	} for (int i = 1; i <= x; i ++) {
		suf[i] = query(i, n - 1);
	}
	
	l = r = x, a[x] = 0, vis[0] = 1;
	for (int j = x + 1; j < Maxn; j += (j & (-j))) {
		tr[j] ++;
	}
	for (int i = 1; i < n; i ++) {
		if (pre[r] == i) {
			L = r, R = n - 1, MID = 0;
			while (L <= R) {
				MID = (L + R) >> 1;
				if (pre[MID] == i) {
					r = MID + 1, L = MID + 1;
				} else {
					R = MID - 1;
				}
			} a[r] = i, vis[i] = 1;
			for (int j = r + 1; j < Maxn; j += (j & (-j))) {
				tr[j] ++;
			}
		} else if (suf[l] == i) {
			L = 0, R = l, MID = 0;
			while (L <= R) {
				MID = (L + R) >> 1;
				if (suf[MID] == i) {
					l = MID - 1, R = MID - 1;
				} else {
					L = MID + 1;
				}
			} a[l] = i, vis[i] = 1;
			for (int j = l + 1; j < Maxn; j += (j & (-j))) {
				tr[j] ++;
			}
		} else {
			L = l, R = r, MID = x = l + 1;
			while (L <= R) {
				MID = (L + R) >> 1;
				trres = 0;
				for (int j = MID + 1; j; j -= (j & (-j))) {
					trres += tr[j];
				} for (int j = l + 1; j; j -= (j & (-j))) {
					trres -= tr[j];
				} if (trres == MID - l) {
					x = MID + 1, L = MID + 1;
				} else {
					R = MID - 1;
				}
			} a[x] = i, vis[i] = 1;
			for (int j = x + 1; j < Maxn; j += (j & (-j))) {
				tr[j] ++;
			}
		}
	}
	
	vector<int>().swap(res);
	for (int i = 0; i < n; i ++) {
		res.push_back(a[i]);
	} return res;
}
