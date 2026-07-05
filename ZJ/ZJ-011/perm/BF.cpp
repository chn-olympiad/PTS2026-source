#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
	return;
}

int getZ(int l, int r) {
	if (l == r) {
		return l;
	}
	int mid = (l + r) >> 1;
	if (query(0, mid)) {
		return getZ(l, mid);
	}
	else {
		return getZ(mid + 1,  r);
	}
}
vector<int> perm(int n) {
	vector<int> ans(n);
	stack<int, vector<int>> stk;
	int pos = getZ(0, n - 1);
	ans[pos] = 0;
	int lt = pos, rt = pos, cur = 1;
	while (lt > 0 && rt < n - 1) {
		int tmp = query(0, rt);
		if (tmp > cur) {
			while ((tmp = query(--lt, rt)) == cur) {
				stk.push(lt);
			}
			ans[lt] = cur;
		}
		else {
			while ((tmp = query(lt, ++rt)) == cur) {
				stk.push(rt);
			}
			ans[rt] = cur;
		}
		for (int i = cur + 1; i < tmp; ++i) {
			assert(!stk.empty());
			ans[stk.top()] = i;
			stk.pop();
		}
		cur = tmp;
	}
	while (lt > 0) {
		int tmp = query(--lt, rt);
		if (tmp > cur) {
			ans[lt] = cur;
			for (int i = cur + 1; i < tmp; ++i) {
				assert(!stk.empty());
				ans[stk.top()] = i;
				stk.pop();
			}
			cur = tmp;
		}
		else {
			stk.push(lt);
		}
	}
	while (rt < n - 1) {
		int tmp = query(lt, ++rt);
		if (tmp > cur) {
			ans[rt] = cur;
			for (int i = cur + 1; i < tmp; ++i) {
				assert(!stk.empty());
				ans[stk.top()] = i;
				stk.pop();
			}
			cur = tmp;
		}
		else {
			stk.push(rt);
		}
	}
	return ans;
}
