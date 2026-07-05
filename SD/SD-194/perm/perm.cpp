#include<bits/stdc++.h>
#include "perm.h"

using namespace std;
using ll = long long;



std::vector<int> perm(int n) {
	vector<int> res(n, -1);
	vector<bool> ok(n, false);
	vector<pair<int, int>> qq;
	int lst = n, res0 = -1;
	for(int i = n - 2 ; i >= 0 ; i --) {
		int q = query(0, i);
		if(q != lst) {
			res[i + 1] = q, ok[q] = true;
		}
			qq.push_back(make_pair(q, i + 1));
		if(q == 0) {
			res0 = i + 1;
		}
		lst = q;
	} 
	if(res0 == -1) {
		res0 = 0, res[0] = 0;
		ok[0] = true;
	}
	lst = n;
	for(int i = 1 ; i <= res0 ; i ++) {
		int q = query(i, n - 1);
		if(q != lst) {
			res[i - 1] = q, ok[q] = true;
		}
		qq.push_back(make_pair(q, i - 1));
		lst = q;
	}
	sort(begin(qq), end(qq), greater<pair<int, int>>());
	queue<int> q;
	for(int i = n - 1 ; i >= 0 ; i --) {
		if(!ok[i]) {
			q.push(i);
		}
	}
	for(auto i : qq) {
		if(res[i.second] == -1) {
			res[i.second] = q.front(), q.pop();
		}
	}
	return res;
} 
void init(int c, int t) {
	
	return;
} 
