#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 30010;
int T, C;
int fa[N];
bool vis[N];
int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
void init(int c, int t) {
	T = t, C = c;
	return ;
}
vector<int> perm(int n) {
	vector <int> a;
	for (int i = 0; i < n; i++) a.push_back(-1);
	for (int i = 0; i < n; i++) fa[i] = i, vis[i] = 0;
	int pl, pr;
	int l = 0, r = n - 1;
	while (l <= r) {
		int mid = (l + r) / 2;
		if (query(0, mid) != 0) {
			pl = pr = mid;
			r = mid - 1;
		}else l = mid + 1;
	}
	a[pl] = 0;
	vis[pl] = 1;
	for (int i = 1; i < n; i++) {
		int ql = query(0, pr);
		int qr = query(pl, n - 1);
		int pos;
		if (ql != i && qr != i) {
			int now = pl;
			while (vis[now] && now <= pr) {
				now = find(now) + 1;
			}
			pos = now;
		}else if (ql != i) {
			l = 0, r = pl;
			while (l <= r) {
				int mid = (l + r) / 2;
				if (query(mid, pr) != i) {
					pos = mid;
					l = mid + 1;
				}else r = mid - 1;
			}
		}else {
			l = pr, r = n - 1;
			while (l <= r) {
				int mid = (l + r) / 2;
				if (query(pl, mid) != i) {
					pos = mid;
					r = mid - 1;
				}else l = mid + 1;
			}
		}
		pl = min(pl, pos);
		pr = max(pr, pos);
		a[pos] = i;
		vis[pos] = 1;
		if (pos > 0 && vis[pos - 1] == 1) fa[find(pos - 1)] = find(pos);
		if (pos < n - 1 && vis[pos + 1] == 1) fa[find(pos)] = find(pos + 1);
	}
	return a;
}
