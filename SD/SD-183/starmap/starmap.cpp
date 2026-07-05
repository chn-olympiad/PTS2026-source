#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}

map <pair <int, vector <set <int> > >, int> f;

int dfs (vector <set <int> > g, int n, int k, int p) {
	if (!p) {
		int sum = 0;
		for (int i = 1; i <= n; ++ i ) sum += g[i].size();
		return sum;
	}
	if (f.count({p, g})) return f[{p, g}];
	int ans = 0, sum = 0;
	for (int i = 1; i <= n; ++ i ) ans += g[i].size(), sum += g[i].size();
	vector <set <int> > G = g;
	for (int i = 0; i < (1 << n); ++ i ) {
		int cnt = 0, x = i;
		while (x) {
			++ cnt;
			x ^= x & -x;
		}
		if (cnt != k) continue;
		set <pair <int, int> > V;
		for (int u = 1; u <= n; ++ u )
		    if (i >> (u - 1) & 1)
		        for (int v = 1; v <= n; ++ v )
		            if ((i >> (v - 1) & 1) && u != v && g[u].count(v))
		                V.insert({{u, v}}), g[u].erase(v); 
		    
		for (int u = 1; u <= n; ++ u )
		    if (i >> (u - 1) & 1)
		        for (int v = 1; v <= n; ++ v )
		            if ((i >> (v - 1) & 1) && u != v && !V.count({u, v}))
		                g[u].insert(v);
		      
		ans = max(ans, dfs(g, n, k, p - 1));
		g = G;
	}
//	cout << "K" << endl;
//	for (int i = 1; i <= n; ++ i )
//	    for (int j : g[i])
//	        cout << i << ' ' << j << endl;
//	    
//	cout << n << ' ' << k << ' ' << p << ' ' << ans << ' ' << sum << endl;
	return f[{p, g}] = ans; 
}

void output (vector <set <int> > g, int n, int k, int p) {
	if (!p) {
		return;
	}
	int ans = 0;
	for (int i = 1; i <= n; ++ i ) ans += g[i].size();
	vector <set <int> > G = g;
	if (dfs(g, n, k, p) == ans) return;
	for (int i = 0; i < (1 << n); ++ i ) {
		int cnt = 0, x = i;
		while (x) {
			++ cnt;
			x ^= x & -x;
		}
		if (cnt != k) continue;
		set <pair <int, int> > V;
		for (int u = 1; u <= n; ++ u )
		    if (i >> (u - 1) & 1)
		        for (int v = 1; v <= n; ++ v )
		            if ((i >> (v - 1) & 1) && u != v && g[u].count(v))
		                V.insert({{u, v}}), g[u].erase(v); 
		    
		for (int u = 1; u <= n; ++ u )
		    if (i >> (u - 1) & 1)
		        for (int v = 1; v <= n; ++ v )
		            if ((i >> (v - 1) & 1) && u != v && !V.count({u, v}))
		                g[u].insert(v);
		      
		ans = max(ans, dfs(g, n, k, p - 1));	
		if (ans == dfs(G, n, k, p)) {
			vector <int> res;
			for (int u = 1; u <= n; ++ u )
			    if (i >> (u - 1) & 1)
			        res.push_back(u);
			     
			invert(res);
			output(g, n, k, p - 1);
			return;
		}
		g = G;
	}
	return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    vector <set <int> > g;
    g.resize(n + 1);
    for (int i = 1; i <= m; ++ i ) {
    	g[u[i - 1]].insert(v[i - 1]);
		g[v[i - 1]].insert(u[i - 1]);  
	}
	f.clear();
    report(dfs(g, n, k, p) / 2);
    output(g, n, k, p);
    return;
}


