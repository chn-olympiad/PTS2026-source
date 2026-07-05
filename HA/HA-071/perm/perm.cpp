#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 3e5;

int pre[N+5], suf[N+5];
bool vis[N+5];

void init(int c, int t)
{
	return ;
}

int pos[N+5];

//int tim;
vector<int> perm(int n)
{
	//printf("Called %d\n", ++tim);
	for (int i = 0; i < n; i++) pre[i] = suf[i] = pos[i] = vis[i] = 0;
	vector<int> ans(n, -1);
	for (int i = n - 2; i >= 0; i--) suf[i + 1] = query(0, i);
	suf[0] = 0;
	for (int i = 1; i < n; i++) pre[i - 1] = query(i, n - 1);
	pre[n - 1] = 0;
	
//	for (int i = 0; i < n; i++) printf("%d ", suf[i]);
//	puts("");

	for (int i = 0; i < n; i++) {
		if (i == 0 || pre[i] != pre[i - 1]) {
			ans[i] = pre[i];
			vis[pre[i]] = 1;
			pos[pre[i]] = i;
		}
	}

	for (int i = n - 1; i >= 0; i--) {
		if (i == n - 1 || suf[i] != suf[i + 1]) {
			ans[i] = suf[i];
			vis[suf[i]] = 1;
			pos[suf[i]] = i;
		}
	}

//	for (int i = 0; i < n; i++) printf("%d ", ans[i]);
//	puts("");

//	int cnt = n - 1;
//	for (int i = 0; i < n; i++) {
//		if (ans[i] != -1) continue;
//		while (vis[cnt]) cnt--;
//		ans[i] = cnt--;
//	}

//	int// L = pos[0], R = pos[0];
//	int// mex = 1;
//	for (int i = 1; i < n; i++) {
//		if (vis[i]) {
//			int oldl = l, oldr = r;
//			L = min(L, pos[i]);
//			R = max(R, pos[i]);
//			if (L != oldl || r != oldr) {
//				mex = query(L, R);
//			}
//		} else {
//			int l = 0, r = L - 1;
//			while (l < r) {
//				int mid = (l + r) / 2;
//				
//			}
//		}
//	}

	int L = 0, R = n - 1, cnt = n - 1;//, ptr = n - 1;
	while (cnt >= 0 && L < R) {
		//printf("cnt=%d L=%d(%d) R=%d(%d)\n", cnt, L, ans[L], R, ans[R]);
		while (cnt >= 0 && vis[cnt]) cnt--;
		if (cnt < 0) break;
		//ptr = min(ans[L], ans[R]);
	//	assert(ans[L] != -1);
	//	assert(ans[R] != -1);
		if (ans[L] > ans[R]) {
			while (L < R && ans[++L] == -1) {
				while (vis[cnt]) cnt--;
				ans[L] = cnt--;
			}
		//	while (ans[--R] == -1) {
		//		while (vis[cnt]) cnt--;
		//		ans[R] = cnt--;
		//	}
		} else {
			while (L < R && ans[--R] == -1) {
				while (vis[cnt]) cnt--;
				ans[R] = cnt--;
			}
//			while (ans[++L] == -1) {
//				while (vis[cnt]) cnt--;
//				ans[L] = cnt--;
//			}
		}
	}

//	for (int i = 0; i < n; i++) printf("%d ", ans[i]);
//	puts("");

	return ans;
}

