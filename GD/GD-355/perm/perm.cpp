#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N = 3e4 + 10;
const int M = 20;
set<int> s;
int l[N], r[N], a[N], pos[N], L[M][M], R[M][M];
bool ok, flag, vis[N];

void init(int c, int t) {
	flag = (c >= 9 && c <= 10);
	return;
}

std::vector<int> solve1(int n) {
	s.clear();
	for (int i = 0; i <= n - 1; i++) l[i] = 0, r[i] = n - 1;
	for (int i = 0; i <= n - 1; i++) s.insert(i); 
	for (int i = 0; i <= n - 1; i++) {
		int w = query(0, i);
		l[w] = i + 1;
		if (w - 1 < *s.begin()) continue;
		auto it = s.upper_bound(w - 1);
		it--;
		vector<int> tmp = {};
		for (auto j = s.begin(); j != it; j++) {
			r[*j] = min(r[*j], i);
			tmp.push_back(*j);
		}
		r[*it] = min(r[*it], i);
		tmp.push_back(*it);  		
		for (auto j : tmp) s.erase(j);
	}
	for (int i = 0; i <= n - 1; i++) a[i] = -1;
 	for (int i = 0; i <= n - 1; i++) if (l[i] == r[i]) a[l[i]] = i;
	int j = 1;
	for (int i = 0; i <= n - 1; i++) 
		if (l[i] != r[i]) {
			while (a[j] != -1 && j + 1 <= n - 1) j++;
			a[j] = i;
		}
	vector<int> res = {};
	for (int i = 0; i <= n - 1; i++) res.push_back(a[i]);
	return res;
}

bool check(int n) {
	for (int i = 0; i <= n - 1; i++) {
		if (!(pos[i] >= l[i] && pos[i] <= r[i])) return false;
		for (int j = 0; j <= n - 1; j++) if (!(R[i][j] >= 0 && pos[i] <= R[i][j] || L[i][j] <= n - 1 && pos[i] >= L[i][j])) return false;
	}
	return true;
}

void dfs(int x, int n) {
	if (ok) return;
	if (x >= n) {
		if (check(n)) {
			ok = true;
			for (int i = 0; i <= n - 1; i++) a[pos[i]] = i;
		}
		return;
	}
	for (int i = 0; i <= n - 1; i++)
		if (!vis[i]) {
			vis[i] = true;
			pos[x] = i;
			dfs(x + 1, n);
			vis[i] = false;
		}
}

std::vector<int> solve2(int n) {
	for (int i = 0; i <= n - 1; i++) l[i] = 0, r[i] = n - 1;
	for (int i = 0; i <= n - 1; i++) for (int j = 0; j <= n - 1; j++) L[i][j] = 0, R[i][j] = n - 1;
	for (int i = 0; i <= n - 1; i++)
		for (int j = i; j <= n - 1; j++) {
			int w = query(i, j);
			R[w][j] = min(R[w][j], i - 1);
			L[w][j] = max(L[w][j], j + 1);
			for (int k = 0; k <= w - 1; k++) {
				l[k] = max(l[k], i);
				r[k] = min(r[k], j);
			}
		}
	for (int i = 0; i <= n - 1; i++) vis[i] = false;
	ok = false;
	dfs(0, n);
	vector<int> res = {};
	for (int i = 0; i <= n - 1; i++) res.push_back(a[i]);
	return res;
}

std::vector<int> perm(int n) {
	return (flag ? solve1(n) : solve2(n));
}
