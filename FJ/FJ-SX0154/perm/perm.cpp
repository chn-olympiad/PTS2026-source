#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
#define inf 2147483647 //9223372036854775807
using namespace std;

void init(int c, int t) {
	return;
}
vector <int> perm(int n) {
	vector <int> p(n);
	int l = 0, r = n - 1;
	{
		int L = 0, R = n - 1;
		while(L < R) {
			int mid = (L + R) >> 1;
			if(query(0, mid)) R = mid;
			else L = mid + 1;
		}
		l = r = L, p[l] = 0;
	}
	stack <int> pos;
	int flg = query(0, r);
	for(int i = 1; i < n; ) {
		int t = 0;
		if(flg > i) {
			while(1) if((t = query(--l, r)) > i) break; 
			else pos.push(l);
			p[l] = i;
		} else {
			while(1) if((t = query(l, ++r)) > i) break;
			else pos.push(r);
			p[r] = i;
			flg = query(0, r);
		}
		for(i++; i < t; i++, pos.pop()) p[pos.top()] = i;
	}
	return p;
}
/*
g++ grader.cpp perm.cpp -o t -std=gnu++14 -O2 -static -Wall

*/