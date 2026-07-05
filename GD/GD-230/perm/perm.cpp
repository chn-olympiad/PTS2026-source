#include "perm.h"
#include <bits/stdc++.h>
#define F(i, l, r) for (int i = l; i <= r; i ++)
#define G(i, r, l) for (int i = r; i >= l; i --)
#define MP make_pair
#define fi first
#define se second
using namespace std;

vector<pair<int, int>> val; 
vector<int> p, pos, pf, sf, vis;

void init(int c, int t) { return ; }
vector<int> perm(int n) {
  int id = n - 1;
  p.resize(n), pf.resize(n), sf.resize(n), vis.resize(n), pos.clear(), val.clear();
  F(i, 0, n - 1) vis[i] = 0;
  pf[n - 1] = sf[0] = n;
  while (id >= 0 && pf[id]) 
	if (-- id >= 0) pf[id] = query(0, id);
  p[++ id] = 0;
  F(i, 1, id) sf[i] = query(i, n - 1);
  F(i, id + 1, n - 1)
  	if (pf[i] != pf[i - 1]) val.push_back(MP(pf[i - 1], i));
  G(i, id - 1, 0)
	if (sf[i] != sf[i + 1]) val.push_back(MP(sf[i + 1], i));
  sort(val.begin(), val.end());
  int l = id, r = id, lpy = sf[id], rqy = pf[id], lst = 1;
  for (pair<int, int> v : val) {
  	if (v.se < l) {
  	  l --;
  	  while (l > v.se) pos.push_back(l --);
  	  vis[p[l] = v.fi] = 1, lpy = sf[l];
	} else {
	  r ++;
	  while (r < v.se) pos.push_back(r ++);
	  vis[p[r] = v.fi] = 1, rqy = pf[r];
	}
	F(i, lst, min(lpy, rqy) - 1)
	  if (!vis[i]) p[pos.back()] = i, pos.pop_back();
	lst = min(lpy, rqy);
  }
  return p;
}
