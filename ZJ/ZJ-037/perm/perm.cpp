#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int a[30005];

void init(int c, int t) {
}

vector<int> perm(int n) {
	int r = n - 1, l = 2, L, R, tn = n, po = 114514;
	L = query(l - 1, n - 1), R = query(0, r - 1);
	priority_queue<int, vector<int>, greater<int>> Q;
	while (L || R) {
		if (!L && !R) {
			break;
		}
		if (L < R) {
			for (int i = R; i < tn; i ++ ) Q.push(i);
			tn = R;
			a[r + 1] = Q.top(); Q.pop();
			r -- ;
			int kR = R;
			while ((R = (r == po - 1) ? 0 : query(0, r - 1)) == kR) {
				a[r + 1] = Q.top();
				Q.pop();
				r -- ;
			}
			if (r == po - 1) R = 0;
			if (!R) po = r + 1;
		} else {
			for (int i = L; i < tn; i ++ ) Q.push(i);
			tn = L;
			a[l - 1] = Q.top(); Q.pop();
			l ++ ;
			int kL = L;
			while ((L = (l == po + 1) ? 0 : query(l - 1, n - 1)) == kL) {
				a[l - 1] = Q.top();
				Q.pop();
				l ++ ;
			}
			if (!L) po = l - 1;	
		}
	}
	a[r + 1] = 0;
	vector<int> p;
	for (int i = 1; i <= n; i ++ ) p.push_back(a[i]);
	return p;
}
