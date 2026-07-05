#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int d[1 << 28];

void init(int c, int t) {
	for (int i = 0; i < (1 << 28); i ++ ) d[i] = __builtin_popcount(i);
}

vector<int> t;
vector<vector<int>> T;

void dfs(int x, int n, int k, int s) {
	if (x == k + 1) {
		T.push_back(t);
		return;
	}
	for (int i = s; i <= n; i ++ ) {
		t.push_back(i);
		dfs(x + 1, n, k, i + 1);
		t.pop_back();
	}
}

int ans, t1, a[30], id[520][520];
__int128 t2, b[30];

void dfs2(int x, int nw, __int128 fg) {
	if (x == 28) {
		if (d[nw] > ans) {
			ans = d[nw];
			t1 = nw;
			t2 = fg;
		}
		return;
	}
	dfs2(x + 1, nw, fg);
	if (b[x]) {
		dfs2(x + 1, nw ^ a[x], fg ^ b[x]);
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	T.clear(); t.clear();
	dfs(1, n, k, 1);
	int tt = 0;
	for (int i = 1; i <= n; i ++ ) {
		for (int j = i + 1; j <= n; j ++ ) {
			id[i][j] = id[j][i] = tt ++ ;
		}
	}
	for (int i = 0; i < 30; i ++ ) a[i] = b[i] = 0;
	int rid = 0;
	for (auto i : T) {
		int s = 0;
		__int128 h = 0;
		for (int j = 0; j < i.size(); j ++ ) {
			for (int k = j + 1; k < i.size(); k ++ ) {
				s|=1<<id[i[j]][i[k]];
			}
		}
		h = 1ll << rid;
		for (int l = 27; l >= 0; l -- ) {
			if (s >> l & 1) {
				if (!b[l]) {
					a[l] = s;
					b[l] = h;
					break;
				} else {
					s ^= a[l];
					h ^= b[l];
				}
			}
		}
		rid ++ ;
	}
	int st = 0;
	for (int i = 0; i < m; i ++ ) {
		st |= 1 << id[u[i]][v[i]];
	}
	ans = 0;
	t1 = t2 = 0;
	dfs2(0, st, 0);
	report(ans);
	for (int i = 0; i < T.size(); i ++ ) {
		if (t2 >> i & 1)
			invert(T[i]);
	}
}
