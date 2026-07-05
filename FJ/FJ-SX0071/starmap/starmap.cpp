#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init (int c, int t) {
	
}

bool mp[1000][1000];
int n, m, k, p, tot, _ans;
vector<int> opt[1000];
vector<int> stk;
bool chs[100000], ans[100000];

void enit (int x, int y) {
	if (y == k) {
		for (int i = 1; i <= k; i++) opt[i]. push_back(stk[i - 1]);
		return;
	}
	if (x > n) return;
	stk. push_back(x);
	enit(x + 1, y + 1);
	stk. pop_back();
	enit(x + 1, y);
}

void dfs (int x, int y) {
	int sum = 0;
	for (int i = 1; i <= n; i++)
		for (int j = i; j <= n; j++)
			sum += mp[i][j];
	if (sum > _ans) {
		_ans = sum;
		for (int i = 0; i < tot; i++) ans[i] = chs[i];
	}
	if (y == p || x == tot) return;
	chs[x] = 1;
	for (int i = 1; i < k; i++)
		for (int j = i + 1; j <= k; j++)
			mp[opt[i][x]][opt[j][x]] ^= 1;
	dfs(x + 1, y + 1);
	chs[x] = 0;
	for (int i = 1; i < k; i++)
		for (int j = i + 1; j <= k; j++)
			mp[opt[i][x]][opt[j][x]] ^= 1;
	dfs(x + 1, y);
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	::n = n, ::m = m, ::k = k, ::p = p;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= n; j++)
			mp[i][j] = 0;
	for (int i = 0; i < u. size(); i++) {
		if (u[i] > v[i]) swap(u[i], v[i]);
		mp[u[i]][v[i]] = 1;
	}
	_ans = -1;
	for (int i = 1; i <= k; i++) opt[i]. clear();
	enit(1, 0);
	tot = opt[1]. size();
	dfs(0, 0);
	report(_ans);
	vector<int> rpt;
	for (int i = 0; i < tot; i++) {
		if (ans[i]) {
			for (int j = 1; j <= k; j++) rpt. push_back(opt[j][i]);
			invert(rpt);
			rpt. clear();
		}
	}
}
//What I even can't regard as people are the OIers.
