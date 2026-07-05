#include <bits/stdc++.h>
#include "perm.h"
#define il inline

using namespace std;
const int N = 2e5 + 5;
const int Inf = 2e9;
template <typename T> il void chkmin(int &x, int y) {x = min(x, y);}
template <typename T> il void chkmax(int &x, int y) {x = max(x, y);}

void init(int c, int t) {}

int pos[N], stk[N], top, val[N];
vector <int> perm(int n) {
	vector <int> ans; ans.resize(n);
	for(int i = 0; i < n; i++) pos[i] = -1, val[i] = 0; top = 0;
	int p = 0;
	for(int i = n - 1; i >= 0; i--) {
		if(i == n - 1) val[i] = n;
		else val[i] = query(0, i);
		if(val[i] == 0) {
			p = i + 1; break;
		}
	}
	ans[p] = 0; pos[0] = p;
	int now = val[p];
	for(int i = p + 1; i <= n - 1; i++) {
		int nxt = val[i];
		if(nxt != now) {
			ans[i] = now; pos[now] = i;
		}
		now = nxt;
	}
	if(p > 0) {
		now = query(p, n - 1);
		for(int i = p - 1; i >= 0; i--) {
			int nxt = i == 0 ? val[n - 1] : query(i, n - 1);
			if(nxt != now) {
				ans[i] = now; pos[now] = i;
			}
			now = nxt;
		}	
	}
	int l = p, r = p;
	for(int i = 1; i < n; i++) {
		if(pos[i] == -1) continue;
		if(pos[i] > r) {
			for(int j = r + 1; j < pos[i]; j++) stk[++top] = j;
			r = pos[i];
		}
		else {
			for(int j = l - 1; j > pos[i]; j--) stk[++top] = j;
			l = pos[i];
		}
	}
	top = 0;
	for(int i = 1; i < n; i++) {
		if(pos[i] == -1) {
			ans[stk[++top]] = i;
		}
	}
	return ans;
}
