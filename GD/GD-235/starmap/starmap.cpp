#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
	
}

const int N = 507;

int g[N][N], odd[N], qwq;
vector<vector<int> > opt;

void Invert(vector<int> s, bool flg = 0) {
	opt.push_back(s);
	if (flg) {
		for (int x : s)
			for (int y : s)
				g[x][y] ^= 1;
	}
}

void work(int n, int i, int j, int x, int y) {
	if (j > n || y > n) return ;
//	cout << "???\n";
	vector<int> s;
	for (int p = 1; p <= n && (int) s.size() < qwq - 2; p ++)
		if (p != x && p != y && p != i && p != j) s.push_back(p);
	s.push_back(x);
	s.push_back(i); Invert(s); s.pop_back();
	s.push_back(j); Invert(s); s.pop_back();
	s.pop_back(); s.push_back(y);
	s.push_back(i); Invert(s); s.pop_back();
	s.push_back(j); Invert(s); s.pop_back();
	g[i][x] ^= 1, g[i][y] ^= 1, g[x][i] ^= 1, g[y][i] ^= 1;
	g[j][x] ^= 1, g[j][y] ^= 1, g[x][j] ^= 1, g[y][j] ^= 1;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	opt.clear();
	for (int i = 1; i <= n; i ++)
		for (int j = 1; j <= n; j ++)
			g[i][j] = 1;
	for (int i = 0; i < m; i ++)
		g[u[i]][v[i]] = g[v[i]][u[i]] = 0;
	qwq = k;
	for (int i = 1; i < n - 2; i ++) {
		if (g[i][i + 1]) work(n, i + 1, n, i, i + 2);
		if (k % 2 == 1) {
			int cnt = 0;
			for (int j = i + 2; j <= n; j ++)
				cnt += g[i + 1][j];
			if ((cnt & 1) && i + 2 + k - 2 <= n) {
				vector<int> s; s.push_back(i);
				for (int j = i + 2; j < i + 2 + k - 1; j ++)
					s.push_back(j);
				Invert(s, 1);
			}
		}
//		if (((cnt + tmp) & 1) && i + 3 < n) work(n, i + 2, n, i, i + 3), cout << "why??\n";
		int lst = -1;
		for (int j = i + 1; j <= n; j ++) {
			if (g[i][j]) {
				if (lst == -1) lst = j;
				else work(n, lst, j, i, i + 1), lst = -1;
			}
		}
	}
	int cnt = 0;
	for (int i = 1; i <= n; i ++)
		for (int j = i + 1; j <= n; j ++)
			cnt += (g[i][j] == 0);
	report(cnt);
	for (auto x : opt)
		invert(x);
}
