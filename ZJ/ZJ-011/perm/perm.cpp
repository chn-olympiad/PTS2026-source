#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
	return;
}
vector<int> perm(int n) {
	vector<int> ans(n);
	stack<int, vector<int>> stk;
	int lt = 0, rt = n - 1, lv = query(1, n - 1), rv = query(0, n - 2);
	ans[lt] = lv, ans[rt] = rv;
	for (int i = lv + 1; i < n; ++i) {
		stk.push(i);
	}
	while (lt < rt - 1 && max(lv, rv) > 1) {
		if (lv > rv) {
			int cur = lv, tmp;
			++lt;
			while ((tmp = query(++lt, rt)) == cur) {
				ans[lt - 1] = stk.top();
				stk.pop();
			}
			ans[--lt] = lv = tmp;
			for (int i = max(lv, rv) + 1; i < cur; ++i) {
				stk.push(i);
			}
		}
		else {
			int cur = rv, tmp;
			--rt;
			while ((tmp = query(lt, --rt)) == cur) {
				ans[rt + 1] = stk.top();
				stk.pop();
			}
			ans[++rt] = rv = tmp;
			for (int i = max(lv, rv) + 1; i < cur; ++i) {
				stk.push(i);
			}
		}
		// cerr << lt << ' ' << rt << ' ' << lv << ' ' << rv << '\n';
	}
	for (int i = lt + 1; i < rt; ++i) {
		ans[i] = stk.top();
		stk.pop();
	}
	return ans;
}
