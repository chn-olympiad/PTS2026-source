
#include <bits/stdc++.h>
#include "perm.h"

int C, T;

void init(int c, int t) {
	C = c, T = t;
	return ;
}

//st1-3
std::vector<int> st1_3(int n) {
	std::vector<int> ans(n, -1), vis(n, -1), step;
	int nowl = 0, nowr = 0, lstl = 0, lstr = 0;
	for (int j = 0; j < n; ++j) {
		if (query(0, j) != 0) {
			ans[j] = 0;
			lstl = lstr = j;
			break;
		}
	}
	vis[0] = lstl;
	step.push_back(lstl);
	int val = 0;
	for (int i = 1; i <= n - 1; ) {
		if (query(0, lstr) > i) {//当前区间加左边更大，说明i在左边
			nowl = lstl, nowr = lstr;
			for (int j = lstl - 1; j >= 0; --j) {
				val = query(j, lstr);
				if (val > i) {//若未出现的数变大了，说明当前这个是上一次未出现的数，也就是i
					nowl = j;
					ans[j] = i;//端点是上一次的val
					vis[i] = j;
					i = val;
					step.push_back(nowl - lstl);
					break;
				}
			}
		} else {
			nowl = lstl, nowr = lstr;
			for (int j = lstr + 1; j < n; ++j) {
				val = query(lstl, j);
				if (val > i) {
					nowr = j;
					ans[j] = i;
					vis[i] = j;
					i = val;
					step.push_back(nowr - lstr);
					break;
				}
			}
		}
		lstl = nowl, lstr = nowr;
	}
	lstl = step[0], lstr = step[0];
	int len = (int)step.size();
	for (int i = 1, cnt = 0; i < len; ++i) {
		nowl = lstl, nowr = lstr;
		if (step[i] < 0) {
			nowl += step[i];
			for (int j = nowl + 1; j < lstl; ++j) {
				while (vis[cnt] != -1) ++cnt;
				ans[j] = cnt;
				cnt++;
			}
		} else {
			nowr += step[i];
			for (int j = lstr + 1; j < nowr; ++j) {
				while (vis[cnt] != -1) ++cnt;
				ans[j] = cnt;
				cnt++;
			}
		}
		lstl = nowl, lstr = nowr;
	}
	return ans;
}

//st-all
std::vector<int> st_all(int n) {
	std::vector<int> ans(n, -1), vis(n, -1), step;
	int nowl = 0, nowr = 0, lstl = 0, lstr = 0, l, r, res, anow;
	int val = 0;
	l = 0, r = n - 1, res = n - 1;
	while (l <= r) {
		int md = (l + r) >> 1;
		val = query(0, md);
		if (val > 0) {
			r = md - 1;
			res = md;
		} else {
			l = md + 1;
		}
	}
	lstl = res, lstr = res;
	ans[res] = 0;
	vis[0] = lstl;
	step.push_back(lstl);
	for (int i = 1; i <= n - 1; ) {
		val = query(0, lstr);
		if (val > i) {//当前区间加左边更大，说明i在左边
			nowl = lstl, nowr = lstr;
			l = 0, r = lstl - 1, res = 0, anow = val;
			while (l <= r) {
				int md = (l + r) >> 1;
				val = query(md, lstr);
				if (val > i) {
					l = md + 1;
					res = md;
					anow = val;
				} else {
					r = md - 1;
				}
			}
			nowl = res;
			ans[res] = i;//端点是上一次的val
			vis[i] = res;
			i = anow;
			step.push_back(nowl - lstl);
		} else {
			nowl = lstl, nowr = lstr;
			l = lstr + 1, r = n - 1, res = n - 1, anow = query(lstl, res);
			while (l <= r) {
				int md = (l + r) >> 1;
				val = query(lstl, md);
				if (val > i) {
					r = md - 1;
					res = md;
					anow = val;
				} else {
					l = md + 1;
				}
			}
			nowr = res;
			ans[res] = i;
			vis[i] = res;
			i = anow;
			step.push_back(nowr - lstr);
		}
		lstl = nowl, lstr = nowr;
	}
	lstl = step[0], lstr = step[0];
	int len = (int)step.size();
	for (int i = 1, cnt = 0; i < len; ++i) {
		nowl = lstl, nowr = lstr;
		if (step[i] < 0) {
			nowl += step[i];
			for (int j = nowl + 1; j < lstl; ++j) {
				while (vis[cnt] != -1) ++cnt;
				ans[j] = cnt;
				cnt++;
			}
		} else {
			nowr += step[i];
			for (int j = lstr + 1; j < nowr; ++j) {
				while (vis[cnt] != -1) ++cnt;
				ans[j] = cnt;
				cnt++;
			}
		}
		lstl = nowl, lstr = nowr;
	}
	return ans;
}

std::vector<int> perm(int n) {
	if (C <= 3) {
		return st1_3(n);
	}
	return st_all(n);
}
