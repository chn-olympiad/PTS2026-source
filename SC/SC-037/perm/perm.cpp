#include <bits/stdc++.h>
#include "perm.h"
#define rep(i,a,b) for (int i = a; i <= b; ++ i)
#define per(i,a,b) for (int i = a; i >= b; -- i)
#define ll long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3fLL

using namespace std;

int a[30010], val[30010], lb[30010], rb[30010];
vector< pair<int, int> > vec[30010];

void init(int tid, int T) {
	
}

struct segtree1 {
	int tag[120010];
	
	void create(int u, int l, int r, int n) {
		tag[u] = n - 1;
		if (l == r) return;
		create(u << 1, l, (l + r) / 2, n), create(u << 1 | 1, (l + r) / 2 + 1, r, n);
	}
	
	void update(int u, int l, int r, int x, int y, int k) {
		if (x <= l && r <= y) {
			tag[u] = min(tag[u], k);
			return;
		}
		if (x <= (l + r) / 2) update(u << 1, l, (l + r) / 2, x, y, k);
		if (y > (l + r) / 2) update(u << 1 | 1, (l + r) / 2 + 1, r, x, y, k);
	}
	
	int query(int u, int l, int r, int x) {
		if (l == r) return tag[u];
		if (x <= (l + r) / 2) return min(tag[u], query(u << 1, l, (l + r) / 2, x));
		return min(tag[u], query(u << 1 | 1, (l + r) / 2 + 1, r, x));
	}
}tree1; // maintain rb, chkmin

struct segtree2 {
	int tag[120010];
	
	void create(int u, int l, int r) {
		tag[u] = 0;
		if (l == r) return;
		create(u << 1, l, (l + r) / 2), create(u << 1 | 1, (l + r) / 2 + 1, r);
	}
	
	void update(int u, int l, int r, int x, int y, int k) {
		if (x <= l && r <= y) {
			tag[u] = max(tag[u], k);
			return;
		}
		if (x <= (l + r) / 2) update(u << 1, l, (l + r) / 2, x, y, k);
		if (y > (l + r) / 2) update(u << 1 | 1, (l + r) / 2 + 1, r, x, y, k);
	}
	
	int query(int u, int l, int r, int x) {
		if (l == r) return tag[u];
		if (x <= (l + r) / 2) return max(tag[u], query(u << 1, l, (l + r) / 2, x));
		return max(tag[u], query(u << 1 | 1, (l + r) / 2 + 1, r, x));
	}
}tree2; // maintain lb, chkmax

vector<int> perm(int n) {
	rep (i,0,n - 1) a[i] = -1, val[i] = 0, vector< pair<int, int> >().swap(vec[i]);
	int pos;
	for (pos = n - 2; pos >= 0; -- pos) {
		val[pos] = query(0, pos);
		if (!val[pos]) {
			++ pos;
			break;
		}
	}
	tree1.create(1, 0, n - 1, n);
	tree2.create(1, 0, n - 1);
	val[n - 1] = val[0] = n;
	rep (i,1,pos - 1) val[i] = query(i, n - 1);
	rep (i,pos,n - 1) {
		if (val[i]) tree1.update(1, 0, n - 1, 0, val[i] - 1, i);
		if (val[i] < n) tree2.update(1, 0, n - 1, val[i], val[i], i + 1);
	}
	val[pos] = query(pos, n - 1);
	per (i,pos,0) {
		if (val[i]) tree2.update(1, 0, n - 1, 0, val[i] - 1, i);
		if (val[i] < n) tree1.update(1, 0, n - 1, val[i], val[i], i - 1);
	}
	rep (i,0,n - 1) {
		lb[i] = tree2.query(1, 0, n - 1, i);
		rb[i] = tree1.query(1, 0, n - 1, i);
		assert(lb[i] <= rb[i]);
		vec[lb[i]].emplace_back(i, rb[i]);
	}
	set< pair<int, int> > st;
	rep (i,0,n - 1) {
		for (auto x : vec[i]) st.insert({x.second, x.first});
		assert(!st.empty());
		a[i] = st.begin() -> second;
		st.erase(st.begin());
	}
	vector<int> res(n);
	rep (i,0,n - 1) res[i] = a[i];
//	cerr << pos << endl;
//	rep (i,0,n - 1) cerr << val[i] << " \n"[i == n - 1];
//	rep (i,0,n - 1) cerr << a[i] << " \n"[i == n - 1];
	return res;
}

/*
0 1
7
3 0 4 2 5 6 1

0 1
7
4 5 2 0 3 1 6
*/