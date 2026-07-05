#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

set<int> se[510];

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {

    if (k == 3) {
    	for (int i = 1; i <= n; ++i) se[i].clear();
    	int cnt = 0;
    	for (int i = 1; i <= n; ++i) {
    		for (int j = 1; j <= n; ++j) {
    			if (i != j)
	    			se[i].insert(j);
			}
		}
		
		int ans = 0;
		for (int i = 0; i < m; ++i) {
			se[u[i]].erase(v[i]);
			se[v[i]].erase(u[i]);
			++ans;
		}

		vector<array<int, 3>> opt;
    	for (; p; ) {
    		bool is_ = false;

    		for (int j = 1; j <= n && p; ++j) {
    			while (se[j].size() >= 2 && p) {
    				is_ = true;
    				
    				++ans;
    				int u = *se[j].begin(); se[j].erase(se[j].begin());
    				int v = *se[j].begin(); se[j].erase(se[j].begin());
    				se[u].erase(j);
    				se[v].erase(j);
    				opt.push_back({j, u, v});
    				
    				if (se[u].find(v) != se[u].end()) {
						ans += 2;
						
						se[u].erase(v);
						se[v].erase(u); 
					} else {
						se[u].insert(v);
						se[v].insert(u);
					}
				}
			}
			
			if (!is_) break;
		}
		
		report(ans);
		for (auto v : opt) invert({v[0], v[1], v[2]});
	} else {
		report(n * (n - 1) / 2 - (n * (n - 1) / 2 - m) % (k - 1));
	}
}
