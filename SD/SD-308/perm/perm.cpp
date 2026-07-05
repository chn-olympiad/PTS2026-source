#include <bits/stdc++.h>
#include "perm.h"

int C, T;
void init(int c, int t) {
	C = c;
	srand(time(0));
	return;
}
int Res[30005], Res2[30005];
bool have[30005];
int lst[30005], nex[30005];
std::vector <int> ans;
//vector <int> perm(int n) {
//	ans.resize(n, -1);
//	memset(Res, -1, sizeof Res), memset(Res2, -1, sizeof Res2);
//	memset(have, 0, sizeof have);
//	int l = 0, r = n - 1, pos = n - 1;
//	while (l <= r) {
//		int mid = l + r >> 1;
//		Res[mid] = query(0, mid);
//		if (Res[mid] > 0) pos = mid, r = mid - 1;
//		else l = mid + 1;
//	}
//	for (int i = pos; i < n; i++) {
//		if (~Res[i]) Res[i] = query(0, i);
//	}
//	for (int i = pos - 1; ~i; i--) {
//		if (~Res2[i]) Res2[i] = query(i, n - 1);
//	}
//	ans[pos] = 0, have[0] = 1, lst[pos] = pos;
//	for (int i = pos; i < n - 1; i++) {
//		if (Res[i] < Res[i + 1]) {
//			ans[i + 1] = Res[i], have[Res[i]] = 1;
//			lst[i + 1] = nex[i + 1] = i + 1;
//		} else {
//			lst[i + 1] = lst[i];
//		} 
//	}
//	for (int i = n - 1; i > pos; i--) {
//		if (~ans[i - 1]) continue;
//		nex[i - 1] = nex[i];
//	}
//	for (int i = pos; i < n; i++) {
//		if (lst[i] == i) {
//			int p = i + 1;
//			
//		}
//	}
//}
// E(marks) = 20pts
std::vector <int> perm(int n) {
	ans.resize(n, -1);
	if (C >= 9 && C <= 10) {
		for (int i = 0; i < n; i++) Res[i] = query(0, i);
		for (int i = 0; i < n - 1; i++) {
			if (Res[i] < Res[i + 1]) ans[i] = Res[i], have[Res[i]] = 1;
		} 
		for (int i = 0, j = 0; i < n; i++) {
			if (~ans[i]) continue;
			for (; j < n && have[j]; j++);
			ans[i] = j, have[j] = 1;
		}
		return ans;
	} else if (C >= 11 && C <= 12) {
		int pos = 0, res;
		for (; pos < n; pos++) {
			int tmp = query(0, pos);
			if (tmp) {
				res = tmp - 1;
				break;
			}
		}
		int now = pos;
		for (int i = 0; i <= res; i++) ans[now] = i, now--;
		for (int p = pos + 1; p < n; p++) {
			ans[p] = res + 1;
			int tmp = query(0, p) - 1;
			for (int i = res + 2; i <= tmp; i++) ans[now] = i, now--;
			res = tmp;
		}
		return ans;
	} else if (C >= 13 && C <= 14) {
		
	} else {
		for (int i = 0; i < n; i++) ans[i] = i;
		for (int i = rand(); i; i--) {
			int l = rand() % n, r = rand() % n;
			if (l > r) std::swap(l, r);
			std::swap(ans[l], ans[r]);
		}
		return ans;
	}
}
/*
11 1
8
5 4 2 1 0 3 6 7
*/
