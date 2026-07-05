#include "starmap.h"
#include <bits/stdc++.h>
#define F(i, l, r) for (int i = l; i <= r; i ++)
#define G(i, r, l) for (int i = r; i >= l; i --)
using namespace std;

int ed[507][507];

void init(int c, int t) { return ; }

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  F(i, 1, n) F(j, 1, n) ed[i][j] = 0;
  auto oper = [&](int x, int y) {
  	ed[x][y] ^= 1, ed[y][x] ^= 1;
  };
  F(i, 0, m - 1) oper(u[i], v[i]);
  if (!(k & 1)) {
  	if (k % 4 == 0) {
  	  int lft = n * (n - 1) / 2 - m;
  	  report(n * (n - 1) / 2 - (lft & 1));
	} else report(n * (n - 1) / 2);
	return ;
  }
  vector<vector<int>> ans;
  F(i, 1, n) {
  	vector<int> pos;
  	F(j, 1, n) if (!ed[i][j] && i != j) pos.push_back(j);
  	for (int j = 0; j <= (int) pos.size() - 2; j += 2) {
  	  oper(i, pos[j]), oper(i, pos[j + 1]), oper(pos[j], pos[j + 1]);
  	  vector<int> tmp(3);
	  tmp[0] = i, tmp[1] = pos[j], tmp[2] = pos[j + 1]; 
  	  ans.push_back(tmp);
	}
  } 
  int cnt = 0;
  F(i, 1, n) F(j, i + 1, n) cnt += ed[i][j];
  if (k == 3) {
  	report(cnt);
  	for (auto i : ans) invert(i);
  } else {
  	if ((ans.size() & 1) && k % 4 == 1)
  	  report(cnt - (cnt == n * (n - 1) / 2 ? 3 : 1));
	else report(cnt);
  }
}
