#include <bits/stdc++.h>
#include "perm.h"
#define rep(i,j,k) for(int i=(j); i <= (k); i++)
#define rrep(i,j,k) for(int i=(j); i >= (k); i--)
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair<int, int>;

int que(int l, int r) {
	int x = query(l-1, r-1);
	return x;
}

void init(int c, int t) {
}

int ans[30005];

vector<int> perm(int n) {
	rep(i, 1, n) ans[i] = -1;
	int lst = n;
	rep(i, 2, n) {
		int k = que(i, n);
		if (k < lst) {
			ans[i-1] = k;
			lst = k;
		}
		if (k == 0) break;
	}
	if (lst != 0) ans[n] = 0;
	lst = n;
	rrep(i, n-1, 1) {
		if (ans[i+1] == 0) break;
		int k = que(1, i);
		if (k < lst) {
			ans[i+1] = k;
			lst = k;
		}
	}
	int l = 1, r = n, cur = n-1;
	queue<int> q;
	while (l != r) {
		if (ans[l] == -1) {
			ans[l] = q.front();
			q.pop(), l++;
			continue;
		}
		if (ans[r] == -1) {
			ans[r] = q.front();
			q.pop(), r--;
			continue;
		}
		if (ans[l] > ans[r]) {
			while (cur > ans[l]) {
				q.push(cur), cur--;
			}
			cur--, l++;
		} else {
			while (cur > ans[r]) {
				q.push(cur), cur--;
			}
			cur--, r--;
		}
	}
	vector<int> ret;
	rep(i, 1, n) ret.push_back(ans[i]); 
	return ret;
}
