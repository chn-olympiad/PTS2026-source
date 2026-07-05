#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,j,k) for(int i=(j);i<=k;i++)
#define per(i,j,k) for(int i=(j);i>=k;i--)
const int N = 5e4 + 10;
int ca;
void init(int c, int t) {
	ca = c;
	return;
}
int find(int n) {
	int l = 0, r = n - 1;
	while (l < r) {
		int mid = (l + r) >> 1;
		if (query(l, mid) >= 1) r = mid;
		else l = mid + 1;
	}
	return l;
}
int ops, l, r, k;
int a[N], hh, tt;
set<int> st;
vector<int> perm(int n) {
	hh = 1, tt = 0;
	vector<int> ans(n, -1);
	st.clear();
	rep(i, 1, n) st.insert(i);
	if (ca >= 9 && ca <= 10) ops = 0;
	else ops = find(n);
	l = r = ops, k = 1, ans[ops] = 0, st.erase(ops);
	while (r - l + 1 < n) {
		rep(len, 1, max(n - r - 1, l)) {
			int qu;
			if (l - len >= 0) {
				qu = query(l - len, r);
				if (qu > k) {
					rep(i, l - len, l - 1) {
						if (qu > k) ans[i] = k++, st.erase(i);
						else break;
					}
					int fr = *st.lower_bound(l - len);
					while (k < qu && fr <= r) {
						ans[fr] = k++;
						st.erase(fr);
						fr = *st.lower_bound(l - len);
					}
					while (k < qu) a[++tt] = k++;
					l -= len;
					break;
				}
			}
			if (r + len < n) {
				qu = query(l, r + len);
				if (qu > k) {
					per(i, r + len, r + 1) {
						if (qu > k) ans[i] = k++,st.erase(i);
						else break;
					}
					int fr = *st.lower_bound(l);
					while (k < qu && fr <= r + len) {
						ans[fr] = k++;
						st.erase(fr);
						fr = *st.lower_bound(l);
					}
					while (k < qu) a[++tt] = k++;
					r += len;
					break;
				}
			}
		}
	}
	rep(i, 0, n - 1) {
		if (ans[i] == -1) ans[i] = a[tt--];
	}
//	for (auto i : ans) cout << i << ' ';
//	cout << endl;
	return ans;
}
