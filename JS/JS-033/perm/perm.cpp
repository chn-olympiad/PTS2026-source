#include "perm.h"
#include<bits/stdc++.h>

using i64 = long long;
template<typename T> void chmin(T& a, T b){ a = std::min(a, b); }
template<typename T> void chmax(T& a, T b){ a = std::max(a, b); }
template<typename T> int sz(T a){ return (int)a.size(); }

void OF(std::string file){
	freopen((file + ".in").c_str(), "r", stdin);
	freopen((file + ".out").c_str(), "w", stdout);
}


void init(int c, int t) {
  return;
}
std::vector<int> perm(int n) {
	std::vector<int> res(n, -1), pos(n, -1);
	int pos_0;
	{
		int l = 0, lst = n;
		while(1){
			int cur = query(l + 1, n - 1);
			if(cur < lst){
				res[l] = cur; pos[cur] = l;
				if(cur == 0) break;
			}
			lst = cur, l++;
		}
		pos_0 = l;
	}
	{
		int r = n - 1, lst = n;
		while(r > pos_0){	
			int cur = query(0, r - 1);
			if(cur < lst){
				res[r] = cur; pos[cur] = r;
			}
			lst = cur; r--;
		}
	}
	int l = pos_0 - 1, r = pos_0 + 1;
	std::set<int> rest;
	for(int x = 1; x < n; x++){
		if(pos[x] != -1){
			while(l > pos[x]) rest.insert(l--); if(l == pos[x]) l--;
			while(r < pos[x]) rest.insert(r++); if(r == pos[x]) r++;
		} else {
			pos[x] = *rest.begin(); res[*rest.begin()] = x;
			rest.erase(rest.begin());
		}
	}
	return res;
}