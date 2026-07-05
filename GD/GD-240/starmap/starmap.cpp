#include <bits/stdc++.h>
#include "starmap.h"
#define rep(i,j,k) for(int i=(j); i <= (k); i++)
#define rrep(i,j,k) for(int i=(j); i >= (k); i--)
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair<int, int>;

void init(int x, int y) {
}

struct lkk {
	const lkk *from;
	vector<int> by;
	bitset<9> g[9];
	bool operator == (const lkk & o) const {
		rep(i, 1, 8) if (o.g[i] != g[i]) return 0;
		return 1;
	}
	bool operator < (const lkk & o) const {
		rep(i, 1, 8) rep(j, i+1, 8) {
			if (g[i][j] < o.g[i][j]) return 1;
			if (g[i][j] > o.g[i][j]) return 0;
		} 
		return 0;
	}
	int val() {
		int ret = 0;
		rep(i, 1, 8) ret += g[i].count();
		return ret; 
	}
	lkk inv(vector<int> w) {
		lkk ans = *this;
		bitset<9> k;
		for (int i : w) k.set(i);
		for (int i : w) {
			k.reset(i);
			ans.g[i] ^= k;
		}
		return ans;
	}
};

set<lkk> st;

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	st.clear();
	queue<lkk> q;
	lkk ss;
	ss.from = nullptr;
	rep(i, 0, m-1) {
		if (u[i] > v[i]) swap(u[i], v[i]);
		ss.g[u[i]].set(v[i]);
	}
	st.insert(ss), q.push(ss); 
	while (!q.empty()) {
		lkk w = q.front();
		q.pop();
		rep(i, 0, (1 << n) - 1) {
			vector<int> vc;
			rep(j, 1, n) if (i & (1 << (j-1))) vc.push_back(j);
			if (vc.size() != k) continue;
			lkk nw = w.inv(vc);
			if (!st.count(nw)) {
				nw.from = &(*st.find(w));
				nw.by = vc;
				st.insert(nw);
				q.push(nw);
			} 
		}
	}
	int mx = -1;
	lkk mxx;
	for (lkk s : st) {
		if (s.val() > mx) {
			mx = s.val();
			mxx = s;
		} 
	}
	report(mx);
	stack<vector<int>> ans;
	while (mxx.from != nullptr) {
		ans.push(mxx.by);
		mxx = *mxx.from;
	}
	while (!ans.empty()) {
		invert(ans.top());
		ans.pop();
	}
} 
