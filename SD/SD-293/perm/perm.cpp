#include "perm.h"
#include <iostream>
using namespace std;
int C, T;
vector<int> res;
void init(int c, int t) {
	C = c, T = t;
	return;
}
void solve1(int n) {
	int minn = min(query(0, 0), query(n - 1, n - 1));
	int l = -1, r = n;
	while(l + 1 < r) {
		int mid = (l + r) / 2;
		if(query(0, mid) > minn) r = mid;
		else l = mid;
	}
	res[r] = 0;
	for(int i = r + 1; i < n; i++)
		res[i] = query(0, i - 1);
	for(int i = l; i >= 0; i--)
		res[i] = query(i + 1, n - 1);
}
int queryList[15][15], mark[15], flag = 0;
bool check(int n) {
	for(int i = 0; i < n; i++) {
		for(int j = i; j < n; j++) {
			int cnt[15] = {0};
			for(int k = i; k <= j; k++) cnt[res[k]] = 1;
			int tmp = 0;
			for(int k = 0; k <= n; k++) 
				if(!cnt[k]) {
					tmp = k;
					break;
				}
			if(tmp != queryList[i][j]) return false;
		}
	}
	return true;
}
void dfs(int n) {
	int v = -1;
	for(int i = 0; i < n; i++)
		if(!mark[i]) {
			v = i;
			break;
		}
	if(v == -1 && check(n)) {
		flag = 1;
		return;
	}
	for(int i = 1; i < n - 1; i++) {
		if(res[i] != -1) continue;
		res[i] = v;
		mark[v] = 1;
		dfs(n);
		if(flag) return;
		res[i] = -1;
		mark[v] = 0;
	}
} 
void solve2(int n) {
	for(int i = 0; i < 14; i++) mark[i] = 0;
	flag = 0;
	res[0] = query(1, n - 1);
	res[n - 1] = query(0, n - 2);
	mark[res[0]] = mark[res[n - 1]] = 1;
	for(int i = 0; i < n; i++)
		for(int j = i; j < n; j++)
			queryList[i][j] = query(i, j);	
	dfs(n);
}
vector<int> perm(int n) {
	res.clear();
	for(int i = 0; i < n; i++) res.push_back(-1);
	if(C >= 1 && C <= 3) solve2(n);
	if(C >= 11 && C <= 12) solve1(n);
	return res;
}

