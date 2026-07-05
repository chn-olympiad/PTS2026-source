#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <map>
#include <utility> 
#include "perm.h"
using namespace std;

void init(int c, int t){}

int myquery(int l, int r){
	static map<pair<int, int>, int> dict;
	if (l > r){dict.clear(); return -1;}
	if (dict.find({l, r}) == dict.end()) dict[{l, r}] = query(l, r);
	return dict[{l, r}];
	return query(l, r);
}

int get0(int n){
	int B = sqrt(n);
	for (int l = 0; l < n; l += B){
		int r = min(l + B - 1, n - 1);
		if (myquery(l, r)){
			for (int i = l; i <= r; i += 1)
				if (myquery(i, i)) return i;
		}
	}
}

vector<int> perm(int n){
	vector<int> ans;
	queue<int> blk;
	ans.resize(n, -1);
	myquery(1, 0);
	int l, r;
	l = r = get0(n);
	ans[l] = 0;
	for (int k = 1; k < n; k += 1){
		int res;
		if (myquery(0, r) > k){
			l -= 1;
			while ((res = myquery(l, r)) == k){
				blk.push(l);
				l -= 1;
			}
			ans[l] = k;
		}else{
			r += 1;
			while ((res = myquery(l, r)) == k){
				blk.push(r);
				r += 1;
			}
			ans[r] = k;
		}
		while (k < res - 1){
			k += 1;
			while (ans[blk.front()] != -1) blk.pop();
			ans[blk.front()] = k;
			blk.pop();
		}
	}
	return ans;
}
/*
0 1
6
4 2 3 5 0 1
*/


