#include <bits/stdc++.h>
#include "perm.h"
#define FOR(i, l, r) for (int i = (l); i <= (r); ++i)
#define ROF(i, r, l) for (int i = (r); i >= (l); --i)
#define PII pair<int, int>
#define SZ(v) int((v).size())
#define allc(v) (v).begin(), (v).end()
#define popc(x) __builtin_popcount(x)
#define MP make_pair
#define PB push_back
#define FI first
#define SE second
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
void init(int c, int t) {}
const int N = 3e4 + 5;
int L[N], R[N], l[N], r[N];
vector<PII> vec[N];
priority_queue<PII, vector<PII>, greater<PII>> q;
bool flag[N];
vector<int> perm(int n) {
	vector<int> p(n, 0), posi(n, 0);
	L[n - 1] = n;
	int pos = 0;
	ROF (i, n - 2, 0) {
		L[i] = query(0, i);
		if (!L[i]) {
			pos = i + 1;
			break;
		}
	}
	R[0] = n;
	FOR (i, 1, pos) R[i] = query(i, n - 1);
	FOR (i, 0, n - 1) flag[i] = 0;
	flag[0] = 1;
	p[pos] = 0;
	FOR (i, pos, n - 2) {
		flag[L[i]] = 1;
		if (L[i] != L[i + 1]) p[i + 1] = L[i];
	}
	FOR (i, 1, pos) {
		flag[R[i]] = 1;
		if (R[i] != R[i - 1]) p[i - 1] = R[i];
	}
	FOR (i, 0, n - 1) posi[p[i]] = i;
	l[0] = r[0] = pos;
	FOR (i, 1, n - 1) {
		l[i] = l[i - 1], r[i] = r[i - 1];
		if (flag[i]) {
			if (posi[i] < pos) {
				l[i] = posi[i];
			} else {
				r[i] = posi[i];
			}
		}
	}
	// cerr << pos << '\n';
	// FOR (i, 0, n - 1) {
		// if (flag[i]) {
			// cerr << i <<  ' ' << posi[i] << '\n';
		// }
	// }
	// cerr << "here\n";
	FOR (i, 0, n - 1) vec[i].clear();
	FOR (i, 1, n - 1) {
		if (flag[i]) continue;
		++l[i], --r[i];
		vec[l[i]].PB(MP(r[i], i));
		// cerr << l[i] << ' ' << r[i] << ' ' << i << '\n';
	}
	while (SZ(q)) q.pop();
	// cerr << "here\n";
	FOR (i, 0, n - 1) {
		for (PII x: vec[i]) q.push(x);
		if (p[i] || i == pos) continue;
		p[i] = q.top().SE; q.pop();
	}
	// FOR (i, 0, n  - 1)cerr << p[i] << ' ';
	// cerr << '\n';
	return p;
}
/*
0 1
6
4 2 3 5 0 1
*/