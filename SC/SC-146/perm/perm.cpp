#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {
//    cout << "省选中不应出现交互题吧/fn/dk";
	
	return;
}

int cdn;
bool vis[15];
int num[15];
bool ext[15]; int tans;
int q[15][15];
inline bool check () {
	for (int i = 0; i < cdn; ++ i) {
		tans = 0;
		for (int j = 0; j < cdn; ++ j) ext[j] = false;
		for (int j = i; j < cdn; ++ j) {
			ext[num[j]] = true;
			while (ext[tans]) tans ++;
			if (q[i][j] != tans) return false;
		}
	}
	return true;
}
bool dfs (int x) {
	if (x == cdn) return check();
	for (int i = 0; i < cdn; ++ i) {
		if (vis[i]) continue;
		num[x] = i;
		vis[i] = true;
		if (dfs(x + 1)) return true;
		num[x] = 0;
		vis[i] = false;
	}
	return false;
}
std::vector<int> perm(int n) {
	cdn = n;
	for (int i = 0; i < n; ++ i) {
		for (int j = i; j < n; ++ j) {
			q[i][j] = query(i, j);
		}
	}
	for (int i = 0; i < n; ++ i) vis[i] = false;
	dfs(0);
	vector <int> fnl;
	for (int i = 0; i < n; ++ i) fnl.push_back(num[i]);
    return fnl;
}