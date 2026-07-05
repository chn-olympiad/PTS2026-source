#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

void init(int c, int t) { return; }

vector<int> a, c, res;
vector<vector<int>> ar;
vector<bool> used;
set<int> s, t;

bool check(int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j <= n; j++) t.insert(j);
		for (int j = i; j < n; j++) {
			t.erase(a[j]);
			if (*t.begin() != ar[i][j]) return false;
		}
	}
	return true;
}

bool dfs(int x, int n) {
	if (x == n) return check(n);
	if (a[x] != -1) { return dfs(x + 1, n); }
	for (int i = 1; i < n; i++) if (!used[i]) {
		a[x] = i; used[i] = true;
		if (dfs(x + 1, n)) return true;
		a[x] = -1; used[i] = false;
	}
	return false;
}

vector<int> perm(int n) {
	s.clear();
	a = vector<int>(n, -1); c = vector<int>(n, 0);
	res = vector<int>(n); used = vector<bool>(n, false);
	for (int i = 0; i < n; i++) s.insert(i);
	int p0 = -1;
	for (int i = 0; i < n - 1; i++)
		if (query(i, i) == 1) {
			a[p0 = i] = 0;
			break;
		}
	if (p0 == -1) a[p0 = n - 1] = 0;
	used[0] = true;
	s.erase(0);
	if (p0 == 0) {
		for (int i = 1; i < n; i++) 
			res[i] = query(0, i), c[res[i]]++;
		for (int i = 1; i < n; i++) {
			for (int j = 0; j < n; j++)
				if (!used[j] && !c[j]) {
					a[i] = j;
					used[j] = true;
					s.erase(j);
					break;
				} 
			c[res[i]]--;
		}
		return a;
	}
	if (n <= 10) {
		ar = vector<vector<int>>(n, vector<int>(n));
		for (int i = 0; i < n; i++)
			for (int j = i; j < n; j++)
				ar[i][j] = query(i, j);
		dfs(0, n);
		return a;
	}
	for (int i = 0; i < n; i++) if (i != p0) {
		a[i] = *s.begin();
		s.erase(s.begin());
	}
	return a;
}