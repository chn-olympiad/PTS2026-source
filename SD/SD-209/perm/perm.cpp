#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 110;

int q[N][N], p[N], t[N];
bool vis[N];

void init(int c, int t)
{
	if (c && t) {
		
	}
    return;
}

bool chk(int n)
{
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) t[j] = 0;
		int mex = 0;
		for (int j = i; j < n; j++) {
			t[p[j]] = 1;
			while (mex <= n && t[mex]) mex++;
			if (mex != q[i][j]) return false;
		}
	}
	return true;
}

bool ok = 0;
vector<int> ans;

void dfs(int t, int n)
{
	if (ok) return;
	if (t == n) {
		if (chk(n)) {
			for (int i = 0; i < n; i++) ans.push_back(p[i]);
			ok = 1; 
		}
		return;
	}
	for (int i = 0; i < n; i++) {
		if (vis[i]) continue;
		vis[i] = 1;
		p[t] = i;
		dfs(t + 1, n);
		vis[i] = 0;
	}
}

vector<int> perm(int n)
{
	for (int i = 0; i < n; i++)
		for (int j = i; j < n; j++) {
			q[i][j] = query(i, j);
		}
	ok = 0;
	for (int i = 0; i < n; i++) vis[i] = 0;
	ans.clear();
	dfs(0, n);
	return ans;
}

