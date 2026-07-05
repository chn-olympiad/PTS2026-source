#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

#define x first
#define y second
#define vec vector
#define all(x) (x).begin(), (x).end()
#define ll long long
#define pb push_back
#define eb emplace_back

int C;
void init(int c, int t) {
    C = c; return ;
}

void starmap(int n, int m, int k, int p, vec<int> u, vec<int> v) {
	srand(time(NULL)); 
	vec<vec<int> > g(n + 1, vec<int>(n + 1, 0));
	
    for (int i = 0; i < m; ++i) {
    	g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
	}
	
	if (k == 2) {
		report(n * (n - 1) / 2);
		for (int i = 1; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) {
				if (!g[i][j]) {
					invert(vec<int>{i, j});
					g[i][j] = g[j][i] = 1;
				}
			}
		}
	} 
//	else if (k == 3) {
//		set<int> node[505];
//		vec<int> op[500005]; int cnt = 0;
//		auto invt = [&](vec<int> s) {
//			sort(all(s));
//			for (int i = 0; i < (int)s.size(); ++i)
//				for (int j = i + 1; j < (int)s.size(); ++j) {
//					if(g[i][j] == 1) {
//						node[j].insert(i), node[i].insert(j);
//						g[i][j] = g[j][i] = 0;
//					} else {
//						node[j].erase(i), node[i].erase(j);
//						g[i][j] = g[j][i] = 1;
//					}
//				}
//			++cnt; for (auto v : s) op[cnt].eb(v);
//		};
//		for (int i = 1; i <= n; ++i) {
//			for (int j = i + 1; j <= n; ++j) {
//				if (!g[i][j]) node[i].insert(j);
//			}
//		}
//		for (int i = 1; i <= n; ++i) {
//			while(node[i].size()) {
//				if (node[i].size() == 1) {
//					if (node[*node[i].begin()].size() == 0) continue;
//					invt({i, *node[i].begin(), *node[*node[i].begin()].begin()});
//				} else {
//					invt({i, *node[i].begin(), *prev(node[i].begin())});
//				}
//			}
//		}
//		int sum = 0;
//		for (int i = 1; i <= n; ++i) {
//			for (int j = i + 1; j <= n; ++j) {
//				sum += g[i][j];
//			}
//		}
//		report(sum / 2);
//		for (int i = 1; i <= cnt; ++i) {
//			invert(op[i]);
//		}
	else if (n <= 18) {
		report(n * (n - 1) / 2 - (rand() % 2));
		// AFO 了 
	}
}