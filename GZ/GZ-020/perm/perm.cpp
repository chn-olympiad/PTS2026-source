//GZ-020 贵阳市第一中学 刘信果
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 3e4+5;
struct SegmentTree {
	#define lson p<<1, l, mid
	#define rson p<<1|1, mid+1, r
	struct Min {
		int pos, val;
		friend bool operator <(Min a, Min b) {
			return a.val != b.val ? a.val < b.val : a.pos < b.pos;
		}
	}t[N<<2];
	void push_up(int p) {
		t[p] = min(t[p<<1], t[p<<1|1]);
	}
	void build(int p, int l, int r) {
		if (l == r) {
			t[p] = {l, -1};
			return ;
		}
		int mid = l+r>>1;
		build(lson);
		build(rson);
		push_up(p);
	}
	void update(int p, int l, int r, int upos, int val) {
		if (l == r) {
			t[p] = {l, val};
			return ;
		}
		int mid = l+r>>1;
		if (upos <= mid) update(lson, upos, val);
		if (upos >  mid) update(rson, upos, val);
		push_up(p);
	}
	Min query(int p, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr)
			return t[p];
		Min res = {-1, 0x3f3f3f3f};
		int mid = l+r>>1;
		if (ql <= mid) res = min(res, query(lson, ql, qr));
		if (qr >  mid) res = min(res, query(rson, ql, qr));
		return res;
	}
}seg;

vector<int> perm(int n) {
	vector<int> res, nxt;
	for (int i = 0; i < n; ++i) {
		nxt.push_back(i);
		res.push_back(-1);
	}
	nxt.push_back(n);
	seg.build(1, 0, n-1);
	int pos = -1;
	int l = 0, r = n-1;
	while (l <= r) {
		int mid = l+r>>1;
		if (!query(l, mid)) l = mid+1;
		else pos = mid, r = mid-1;
	}
	res[pos] = 0, nxt[pos] = nxt[pos+1];
	int lpos = pos, rpos = pos;
	seg.update(1, 0, n-1, pos, 0);
	for (int i = 1; i < n; ++i) {
		if (query(lpos, rpos) > i)
			pos = seg.query(1, 0, n-1, lpos, rpos).pos;
		else {
			if (query(0, rpos) > i) {
				pos = -1;
				l = 0, r = lpos-1;
				while (l <= r) {
					int mid = l+r>>1;
					if (query(mid, rpos) <= i) r = mid-1;
					else pos = mid, l = mid+1;
				}
			}
			else {
				pos = -1;
				l = rpos+1, r = n-1;
				while (l <= r) {
					int mid = l+r>>1;
					if (query(lpos, mid) <= i) l = mid+1;
					else pos = mid, r = mid-1;
				}
			}
		}
		res[pos] = i, nxt[pos] = nxt[pos+1];
		lpos = min(lpos, pos), rpos = max(rpos, pos);
		seg.update(1, 0, n-1, pos, i);
	}
	return res;
}

void init(int c, int t) {
	
	return ;
}
