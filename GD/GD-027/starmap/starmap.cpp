#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int C;
void init(int c, int t) { C = c; return; }

int G[505][505], deg[505], M[505][505], tot, ch[1005];
vector<int> ways[1000005];

void par(int n, int k) {
	queue<vector<int> > q; q.push({}), tot = 0;
	while (!q.empty()) {
		vector<int> x = q.front(); q.pop();
		if ((int)x.size() == k) { ways[++tot] = x; continue; }
		int now = (x.size() ? x.back() : 0);
		for (int i = now + 1; i <= n; i++) x.push_back(i), q.push(x), x.pop_back();
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    memset(G, 0, sizeof G), memset(deg, 0, sizeof deg), memset(M, 0, sizeof M);
    for (int i = 0; i < m; i++) G[min(u[i], v[i])][max(u[i], v[i])] = 1, deg[u[i]]++, deg[v[i]]++;
    if (k == 3) {
    	vector<int> od;
	    for (int i = 1; i <= n; i++) if ((deg[i] & 1) == (n & 1)) od.push_back(i);
	    for (int i = 0; i < (int)od.size(); i += 2) M[min(od[i], od[i + 1])][max(od[i], od[i + 1])] = 1;
	    report(n * (n - 1) / 2 - (int)od.size() / 2); 
	    for (int i = 2; i <= n; i++) for (int j = i + 1; j <= n; j++) if (G[i][j] == M[i][j]) invert({1, i, j}), G[1][i] ^= 1, G[1][j] ^= 1, G[i][j] ^= 1;
	}
    else {
    	int ct = 0;
		for (int i = 1; i <= n; i++) ct += ((deg[i] & 1) == (n & 1));
		report(n * (n - 1) / 2 - ct / 2);
		if (n <= 8) {
			par(n, k); int cnt = 0;
	    	while (1) {
	    		bool flg = true;
	    		for (int i = 1; i <= tot; i++) {
	    			int sm = 0;
	    			for (int j = 0; j < k; j++) for (int l = j + 1; l < k; l++) sm += G[ways[i][j]][ways[i][l]];
	    			if (sm >= k * (k - 1) / 2 - sm) continue;
	    			for (int j = 0; j < k; j++) for (int l = j + 1; l < k; l++) G[ways[i][j]][ways[i][l]] ^= 1;
	    			ch[++cnt] = i, flg = false; break;
				}
				if (flg) break;
			}
			int s = 0; for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) s += G[i][j];
			for (int i = 1; i <= cnt; i++) invert(ways[ch[i]]);
		}
	}
}
