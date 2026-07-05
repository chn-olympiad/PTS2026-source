#include<bits/stdc++.h>
#include "perm.h"
#define nmf(i,s,e) for(int i=s;i<=e;i++)
#define ref(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
typedef long long LL;
typedef unsigned long long uLL;
int _c;

void init(int c, int t) {
	_c = c;
	return;
}

namespace DSU {
	int fa[30004];
	void init(int n) {
		nmf(i, 0, n)fa[i] = i;
	}
	int find(int x) {
		return (fa[x] == x) ? x : (fa[x] = find(fa[x]));
	}
	bool query(int x, int y) {
		return find(x) == find(y);
	}
}

map<pair<int, int>, int> vis;
int myquery(int l, int r) {
	if (vis.count(make_pair(l, r))) {
		return vis[make_pair(l, r)];
	}
	if (vis.size() >= 60000)return query(l, r);
	vis[make_pair(l, r)] = query(l, r);
	return vis[make_pair(l, r)];
}


int find0(int l, int r) {
	if (_c == 9 || _c == 10)return 0;
	if (l == r)return l;
	int mid = (l + r) >> 1;
	if (myquery(l, mid))return find0(l, mid);
	else return find0(mid + 1, r);
}

int pos[30004];


vector<int> perm(int n) {
	vis.clear();
	DSU::init(n);
	int L = find0(0, n - 1), R = L;
	pos[0] = L;
	DSU::fa[L] = L + 1;
	nmf(i, 1, n - 2) {
//		cout << "L : " << L << ' ' << "R : " << R << endl;
		if (R - L >= i) {
			if (myquery(L, R) > i) {
				pos[i] = DSU::find(L);
				DSU::fa[pos[i]] = DSU::find(pos[i] + 1);
				continue;
			}
		}
		int res = -1;
		if (myquery(0, R) > i) {
			int l = 0, r = L - 1;
			while (l < r) {
				int mid = (l + r) >> 1;
				if (myquery(mid + 1, n - 1) > i) {
					l = mid + 1;
				} else {
					r = mid;
				}
			}
			res = l;
			L = res;
		} else {
			int l = R + 1, r = n - 1;
			while (l < r) {
				int mid = (l + r) >> 1;
				if (myquery(0, mid) > i) {
					r = mid;
				} else {
					l = mid + 1;
				}
			}
			res = l;
			R = res;
		}
		pos[i] = res;
		DSU::fa[res] = DSU::find(res + 1);
	}
	pos[n - 1] = DSU::find(0);
	vector<int> ans(n, 0);
	nmf(i, 0, n - 1)ans[pos[i]] = i;
	return ans;
}