#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int maxn = 105;

void init(int c, int T) {
	freopen("perm.in", "r", stdin);
	freopen("perm.out", "w", stdout);
	return;
}

int a[maxn][maxn], ans[maxn], tmp[maxn];

bitset <maxn> vis;

bool flag;

void dfs(int x, int n) {
	if(flag) return;
	if(x == n) {
		flag = 1;
		for(int i = 0; i < n; i++) {
			for(int j = i; j < n; j++) {
				for(int k = i; k <= j; k++) tmp[k] = ans[k];
				sort(tmp + i, tmp + j + 1);
				int now = 0;
				for(int k = i; k <= j; k++) {
					if(now != tmp[k]) break;
					now++;
				}
				if(now != a[i][j]) {
					flag = 0;
					break;
				}
			}
			if(!flag) break;
		}
		return;
	}
	for(int i = 0; i < n; i++) {
		if(vis[i]) continue;
		vis[i] = 1;
		ans[x] = i;
		dfs(x + 1, n);
		vis[i] = 0;
		if(flag) break;
	}
	return;
}

vector <int> perm(int n) {
	flag = 0;
	vis.reset();
	for(int i = 0; i < n; i++)
		for(int j = i; j < n; j++)
			a[i][j] = query(i, j);
	dfs(0, n);
	vector <int> res(n);
	for(int i = 0; i < n; i++) res[i] = ans[i];
	return res;
}