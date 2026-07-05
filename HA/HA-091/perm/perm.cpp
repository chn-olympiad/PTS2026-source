#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t){
	return ;
}

std::vector<int> perm(int n){
	struct fn{
		int l, r, id;
		bool operator < (const fn &t)const{
			return r - l + 1 < t.r - t.l + 1;
		} 
	};

	vector<int> res(n);
	vector<fn> tmp(n);
	for (int i = 0; i < n; i++) res[i] = -1;
	for (int i = 0; i < n; i++) tmp[i] = {0, n - 1, i};
	
	int l = 0, r = n - 1, mid;
	while (l < r){
		mid = (l + r) >> 1;
		if (query(l, mid) == 0) l = mid + 1;
		else r = mid;
	}
	int ml = r, mr = r; tmp[0] = {ml, mr, 0};
	
	for (int i = 1; i < n; i++){
		int m = query(ml, mr);
		int last;
		if (m > i) tmp[i] = {ml, mr, i};
		else {
			last = m;
			for (int j = ml - 1; j >= 0; j--){
				auto t = query(j, mr);
				if (last <= i && t >= i + 1){
					tmp[i] = {j, j, i}, ml = j;
					break; 
				} 
				if (last > i + 1) break;
				last = t;
			}
			if (tmp[i].l == tmp[i].r) continue;
			for (int j = mr + 1; j < n; j++){
				auto t = query(ml, j);
				if (last <= i && t >= i + 1){
					tmp[i] = {j, j, i}, mr = j;
					break; 
				}
				if (last > i + 1) break;
				last = t;
			}
		}
	}
	
	sort(tmp.begin(), tmp.end());
	
	for (auto i : tmp){
		for (int j = i.l; j <= i.r; j++){
			if (res[j] == -1){
				res[j] = i.id;
				break;
			}
		}
	}
	
	return res;
}
