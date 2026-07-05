//GZ-020 贵阳市第一中学 刘信果
#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int con[10][10], t, N, K, P, mx;
vector<int> chg[100];
vector<int> ans;

int used[10];
void getChg(int k, int lim) {
	if (k == K+1) {
		++t;
		for (int i = 1; i <= N; ++i)
			if (used[i]) chg[t].push_back(i);
	}
	for (int i = lim+1; i <= N; ++i)
		used[i] = 1, getChg(k+1, i), used[i] = 0;
}
void run(vector<int> p) {
	for (int i = 0; i < p.size(); ++i)
		for (int j = i+1; j < p.size(); ++j)
			con[p[i]][p[j]] ^= 1;
}
int count() {
	int cnt = 0;
	for (int i = 0; i <= N; ++i)
		for (int j = i+1; j <= N; ++j)
			cnt += con[i][j];
	return cnt;
}
void solve() {
	getChg(1, 0);
	mx = count();
	for (int i = 1; i <= 15000; ++i) {
		vector<int> list, now;
		for (int j = 1; j <= 20; ++j)
			list.push_back((rand()*2333-1)%t+1);
		for (int j : list) {
			run(chg[j]);
			now.push_back(j);
			int cnt = count();
			if (cnt > mx) {
				mx = cnt;
				ans = now;
			}
		}
		for (int j : list)
			run(chg[j]);
	}
	report(mx);
	for (int v : ans)
		invert(chg[v]);
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	memset(con, 0, sizeof con);
	for (int i = 1; i <= 70; ++i)
		chg[i].clear();
	ans.clear();
	N = n, K = k, P = p;
	for (int i = 0; i < m; ++i)
		con[v[i]][u[i]] = con[u[i]][v[i]] = 1;
	solve();
}

void init(int c, int t) {
	
	return ;
}
