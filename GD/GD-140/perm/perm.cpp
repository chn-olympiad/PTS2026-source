#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
constexpr int MAXN = 3e4 + 9, INF = 0x3f3f3f3f;
int C, T, N;
void init(int c, int t) {
	C = c, T = t;
	return;
}
vector<int> ve;
int ask10[1009][1009], mn[MAXN], mx[MAXN];
struct SEG1 {
	int t[MAXN << 2], lazy[MAXN << 2];
	void build(int p, int l, int r) {
		t[p] = lazy[p] = INF;
		if(l == r) return;
		int mid = (l + r) >> 1;
		build(p << 1, l, mid);
		build(p << 1 | 1, mid + 1, r);
	}
	void push_down(int p) {
		if(lazy[p] == INF) return;
		t[p << 1] = min(t[p << 1], lazy[p]);
		lazy[p << 1] = min(lazy[p << 1], lazy[p]);
		t[p << 1 | 1] = min(t[p << 1 | 1], lazy[p]);
		lazy[p << 1 | 1] = min(lazy[p << 1 | 1], lazy[p]);
		lazy[p] = INF;
	}
	void update(int p, int l, int r, int nl, int nr, int v) {
		if(nl <= l && r <= nr) {
			t[p] = min(t[p], v);
			lazy[p] = min(lazy[p], v);
			return;
		}
		push_down(p);
		int mid = (l + r) >> 1;
		if(nl <= mid) update(p << 1, l, mid, nl, nr, v);
		if(nr > mid) update(p << 1 | 1, mid + 1, r, nl, nr, v);
	}
	int query(int p, int l, int r, int x) {
		if(l == r) return t[p];
		push_down(p);
		int mid = (l + r) >> 1;
		if(x <= mid) return query(p << 1, l, mid, x);
		else return query(p << 1 | 1, mid + 1, r, x);
	}
}seg1;
struct SEG2 {
	int t[MAXN << 2], lazy[MAXN << 2];
	void build(int p, int l, int r) {
		t[p] = lazy[p] = -1;
		if(l == r) return;
		int mid = (l + r) >> 1;
		build(p << 1, l, mid);
		build(p << 1 | 1, mid + 1, r);
	}
	void push_down(int p) {
		if(lazy[p] == INF) return;
		t[p << 1] = max(t[p << 1], lazy[p]);
		lazy[p << 1] = max(lazy[p << 1], lazy[p]);
		t[p << 1 | 1] = max(t[p << 1 | 1], lazy[p]);
		lazy[p << 1 | 1] = max(lazy[p << 1 | 1], lazy[p]);
		lazy[p] = -1;
	}
	void update(int p, int l, int r, int nl, int nr, int v) {
		if(nl <= l && r <= nr) {
			t[p] = max(t[p], v);
			lazy[p] = max(lazy[p], v);
			return;
		}
		push_down(p);
		int mid = (l + r) >> 1;
		if(nl <= mid) update(p << 1, l, mid, nl, nr, v);
		if(nr > mid) update(p << 1 | 1, mid + 1, r, nl, nr, v);
	}
	int query(int p, int l, int r, int x) {
		if(l == r) return t[p];
		push_down(p);
		int mid = (l + r) >> 1;
		if(x <= mid) return query(p << 1, l, mid, x);
		else return query(p << 1 | 1, mid + 1, r, x);
	}
}seg2;
int tre[MAXN];
bitset<MAXN> vis;
void shuff(vector<int> &ve) {
	mt19937 rnd(time(0));
	for(int i = 0; i < (int)ve.size(); i++) swap(ve[i], ve[(i + rnd()) % ve.size()]); 
}
int mex(vector<int> &ve, int beg, int ed) {
	bitset<MAXN> bs;
	for(int i = beg; i <= ed; i++) bs[ve[i]] = 1;
	for(int i = 0; i < MAXN; i++) if(!bs[i]) return i;
}
bool chk(vector<int> &ve) {
	for(int i = 0; i < N; i++) for(int j = i; j < N; j++) if(mex(ve, i, j) != ask10[i][j]) {
//		cout << i << ' ' << j << ' ' << mex(ve, i, j) << ' ' << ask10[i][j] << '\n';
		return 0;
	}
	return 1;
}
void solve10() {
	vis.set();
	for(int i = 0; i < N; i++) for(int j = i + 1; j < N; j++) ask10[i][j] = 0;
	for(int i = 0; i < N; i++) ve[i] = -1;
	int pos = -1;
	
	int l = 0, r = N - 1;
	while(l < r) {
//		cout << l << ' ' << r << '\n';
		int mid = (l + r) >> 1;
		ask10[l][mid] = query(l, mid);
		if(ask10[l][mid]) r = mid;
		else l = mid + 1;
	}
	pos = l;
//	cout << query(pos, pos);
	
	for(int i = 0; i < N; i++) {
		if(i == pos) ask10[i][i] = 1;
		else ask10[i][i] = 0;
	}
	for(int i = 0; i < N; i++) for(int j = i + 1; j < N; j++) if(!ask10[i][j]) ask10[i][j] = query(i, j);
	ve[pos] = 0;
	for(int i = 1; i < N; i++) for(int j = i; j < N; j++) if(ask10[i][j] < ask10[i - 1][j]) ve[i - 1] = ask10[i][j];
	for(int i = 0; i < N; i++) for(int j = i; j < N - 1; j++) if(ask10[i][j] < ask10[i][j + 1]) ve[j + 1] = ask10[i][j];
	for(int i = 0; i < N; i++) if(ve[i] != -1) vis[ve[i]] = 0;
	vector<int> poss, choice;
	for(int i = 0; i < N; i++) {
		if(ve[i] == -1) poss.push_back(i);
		if(vis[i]) choice.push_back(i);
	} 
//	do {
//		shuff(poss);
//		for(long long unsigned i = 0; i < poss.size(); i++) ve[poss[i]] = choice[i];
////		for(auto i : ve) cout << i << ' ';
////		cout << '\n';
//	} while(!chk(ve));
	do {
//		shuff(poss);
		for(long long unsigned i = 0; i < poss.size(); i++) ve[poss[i]] = choice[i];
//		for(auto i : ve) cout << i << ' ';
//		cout << '\n';
	} while(!chk(ve) && next_permutation(poss.begin(), poss.end()));
}
int nnq;
void solveB() {
	int l = 0, r = N - 1, nq = 1;
	while(l < r) {
		int mid = (l + r) >> 1;
		if(query(l, mid)) r = mid;
		else l = mid + 1;
	}
	int pos = l;
	ve[pos] = 0;
	while(l != 0 || r != N - 1) {
		int llq, rrq;
		if(l > 0) llq = query(l - 1, r);
		if(l > 0 && llq > nq) {
			ve[--l] = nq;
			for(int d = 1; d < llq - nq; d++) ve[++r] = nq + d;
			nq = llq;
		} else if(r < N - 1) {
			rrq = query(l, r + 1);
			ve[++r] = nq;
			for(int d = 1; d < rrq - nq; d++) ve[--l] = nq + d;
			nq = rrq;
		}
	}
}
std::vector<int> perm(int n) {
	ve.clear();
	ve.resize(n);
	N = n;
	if(C == 1 || C == 2 || C == 3) solve10();
	else if(C == 11 || C == 12) solveB();
	else solve10();
	return ve;
}

