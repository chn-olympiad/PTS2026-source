#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t){
    return;
}
vector<int> perm(int n){
	int X = query(1, n - 1), Y = query(0, n - 2);
	vector<int> vec(n, -1);
	vec[0] = X, vec[n - 1] = Y;
	int now = Y, lst = n - 1;
	for(int i = n - 3; now && i >= 0; --i){
		int x = query(0, i);
		if(x < now){
			now = x; vec[i + 1] = x;
			lst = i + 1;
		}
	}
	if(X == 0) lst = 0;
	now = X;
	for(int i = 2; i <= lst; ++i){
		int x = query(i, n - 1);
		if(x < now){
			now = x; vec[i - 1] = x;
		}
	}
	vector<int> a(n, -1);
	for(int i = 0; i < n; ++i) if(vec[i] != -1){
		a[vec[i]] = i;
	}
	queue<int> q;
	int L = a[0], R = a[0];
	for(int i = 1; i < n; ++i) if(a[i] != -1){
		for(int j = a[i] + 1; j < L; ++j) q.push(j);
		for(int j = R + 1; j < a[i]; ++j) q.push(j);
		L = min(L, a[i]), R = max(R, a[i]);
	}
	now = 0;
	while(!q.empty()){
		while(a[now] != -1) now++;
		vec[q.front()] = now; now++; q.pop();
	}
	return vec;
}
