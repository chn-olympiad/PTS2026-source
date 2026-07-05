#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
typedef pair<int, int> pii;
#define fi first
#define se second 

void init(int c, int t) { return; }

vector<int> perm(int n) {
    vector<int> p(n, -1), q(n, 0); int pos = -1;
    priority_queue<pii> pq;
	for (int i = 1, lst = n; i < n; i++) {
		int tmp = query(i, n - 1);
		if (tmp < lst) {
			p[i - 1] = tmp, lst = tmp, q[tmp] = 1;
			if (!tmp) { pos = i - 1; break; }
		}
		else pq.push({lst, i - 1});
	}
	for (int i = n - 2, lst = n; i >= pos; i--) {
		int tmp = query(0, i);
		if (tmp < lst) {
			p[i + 1] = tmp, lst = tmp, q[tmp] = 1;
			if (!tmp) break;
		}
		else pq.push({lst, i + 1});
	}
	for (int i = n - 1; ~i; i--) if (!q[i]) p[pq.top().se] = i, pq.pop();
	return p; 
}
