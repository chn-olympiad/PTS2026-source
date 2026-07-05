#include "perm.h"
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
using namespace std;

void init(int c, int t) {}

vector<int> perm(int n){
	vector<int> ret(n, -1);
	int lst = n, pos = n;
	rep(i, 1, n-1){
		int t = query(i, n-1);
		if(!t) {pos = i-1; break;}
		if(t != lst) ret[i-1] = t, lst = t;
	}
	ret[pos] = 0;
	lst = n;
	per(i, n-2, pos){
		int t = query(0, i);
		if(t != lst) ret[i+1] = t, lst = t;
	}
	vector<pair<int, int>> a, b;
	int mn = n;
	rep(i, 0, pos-1){
		if(~ret[i]) mn = ret[i];
		else a.push_back({mn, i});
	}
	mn = n;
	per(i, n-1, pos+1){
		if(~ret[i]) mn = ret[i];
		else b.push_back({mn, i});
	}
	vector<bool> vis(n, false);
	rep(i, 0, n-1) if(~ret[i]) vis[ret[i]] = 1;
	int pa = 0, pb = 0;
	per(i, n-1, 0) if(!vis[i]){
		if(pb == (int)b.size() || (pa < (int)a.size() && a[pa] > b[pb]))
			ret[a[pa++].second] = i;
		else ret[b[pb++].second] = i;
	}
	return ret;
}
