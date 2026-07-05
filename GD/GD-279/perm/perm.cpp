#include "perm.h"
#include <iostream>

using namespace std;

const int N = 3e4 + 5;

bool vis[N];
int g[2005][2005];
int C;

int Que(int l, int r) {
	if (l > 1000 || r > 1000) return query(l, r);
	if (g[l][r] != -1) return g[l][r];
	g[l][r] = query(l, r);
	return g[l][r];
}

std::vector<int> normal(int n) {
	for (int i = 0; i <= 1000; i ++) for (int j = i; j <= 1000; j ++) g[i][j] = -1;
	std::vector<int> ans; ans.resize(n);
	for (int i = 0; i < n; i ++) vis[i] = 0, ans[i] = -1;
	int l = 0, r = n - 1, L = 0, R = 0;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (query(l, mid) != 0) r = mid - 1, L = mid;
		else l = mid + 1;
	}
	R = L, vis[L] = 1, ans[L] = 0;
	for (int i = 1; i < n; i ++) {
//		printf("i = %d, L = %d, R = %d\n", i, L, R);
		int lst = -1, f = 0;
		for (int j = 0; j <= L; j ++) {
			if (j < L && vis[j]) continue;
			int now = Que(j, R);
			if (now == i && lst > i) {
				L = j - 1, vis[j - 1] = 1, ans[j - 1] = i;
				f = 1; break;
			}
			lst = now;
		}
		if (f) continue;
		lst = -1;
		for (int j = R; j < n; j ++) {
			if (j > R && vis[j]) continue;
			int now = Que(L, j);
			if (now > i && lst == i) {
				R = j, vis[j] = 1, ans[j] = i;
				f = 1; break;
			}
			lst = now;
		}
		if (f) continue;
		for (int j = L + 1; j < R; j ++) {
			if (vis[j]) continue;
			vis[j] = 1, ans[j] = i; break;
		}
	}
	return ans;
}

std::vector<int> sp1(int n) {
	for (int i = 0; i <= 1000; i ++) for (int j = i; j <= 1000; j ++) g[i][j] = -1;
	std::vector<int> ans; ans.resize(n);
	for (int i = 0; i < n; i ++) vis[i] = 0, ans[i] = -1;
	vis[0] = 1, ans[0] = 0;
	int lst = 1;
	for (int i = 1; i < n; i ++) {
		int now = query(0, i);
		if (now != lst) {
			ans[i] = lst, vis[lst] = 1;
		}
		lst = now;
	}
	vector<int> id;
	for (int i = 1; i < n; i ++) {
		if (ans[i] == -1) id.push_back(i);
	}
	int t = 0;
	for (int i = 1; i < n; i ++) {
		if (!vis[i]) ans[id[t ++]] = i;
	}
	return ans;
}

int f[30005];

std::vector<int> sp2(int n) {
	for (int i = 0; i <= 1000; i ++) for (int j = i; j <= 1000; j ++) g[i][j] = -1;
	std::vector<int> ans; ans.resize(n);
	for (int i = 0; i < n; i ++) vis[i] = 0, ans[i] = -1, f[i] = -1;
	int l = 0, r = n - 1, L = 0, R = 0;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (query(l, mid) != 0) r = mid - 1, L = mid;
		else l = mid + 1;
	}
	R = L, vis[L] = 1, ans[L] = 0;
	int now = 1;
	while (L > 0 || R < n - 1) {
		if (L > 0) {
			int get = query(L - 1, R);
			if (get == now + 1) {
				ans[L - 1] = now;
				now ++, L --;
			} else {
				ans[R + 1] = now;
				now ++, R ++;
			}
		} else {
			while (R < n - 1) {
				ans[ ++ R] = now ++;
			}
			break;
		}
	}
	return ans;
}

std::vector<int> perm(int n) {
	if (C == 9 || C == 10) return sp1(n);
	else if (C == 11 || C == 12) return sp2(n);
	return normal(n);
}

void init(int c, int t) {
	C = c;
	return;
}
