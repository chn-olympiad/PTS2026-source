#include<bits/stdc++.h>

using i64 = long long;
template<typename T> void chmin(T& a, T b){ a = std::min(a, b); }
template<typename T> void chmax(T& a, T b){ a = std::max(a, b); }
template<typename T> int sz(T a){ return (int)a.size(); }

#include "starmap.h"

int type;
void init(int c, int t) {
	type = c;
}


void starmap(int n, int m, int k, int p, std::vector<int> u,
  std::vector<int> v) {
	std::vector<std::vector<bool> > adj(n, std::vector<bool>(n, true));
	
	for(int i = 0; i < n; i++) adj[i][i] = 0;
	for(int i = 0; i < m; i++){
		adj[--u[i]][--v[i]] = 0;
		adj[v[i]][u[i]] = 0;
	}
	
	std::vector<std::vector<int> > rec;
	if(k == 2){
		while(1){
			bool exist = false;
			for(int i = 0; i < n; i++) if(std::count(adj[i].begin(), adj[i].end(), true) >= 1){
				exist = true;
				int u = -1;
				for(int j = 0; j < n; j++) if(adj[i][j]) {
					if(u == -1){ u = j; break; }
				}
				adj[i][u] = adj[u][i] = 0;
				rec.push_back({i + 1, u + 1});
			}
			if(not exist) break;
		}
	} else if(k == 3){
		while(1){
			bool exist = false;
			for(int i = 0; i < n; i++) if(std::count(adj[i].begin(), adj[i].end(), true) >= 2){
				exist = true;
				int u = -1, v = -1;
				for(int j = 0; j < n; j++) if(adj[i][j]) {
					if(u == -1) u = j;
					else { v = j; break; }
				}
				adj[i][u] = 0, adj[i][v] = 0, adj[u][v] = not adj[u][v];
				adj[u][i] = 0, adj[v][i] = 0, adj[v][u] = not adj[v][u];
				rec.push_back({i + 1, u + 1, v + 1});
			}
			if(not exist) break;
		}
	} else {
		std::vector<int> deg(n);
		for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) deg[i] += adj[i][j];
		std::vector<std::vector<bool> > inq(n, std::vector<bool>(n));
		std::queue<std::pair<int, int> > Q;
		auto inv = [&](int x, int y){
			deg[x] -= adj[x][y];
			deg[y] -= adj[x][y];
			adj[x][y] = not adj[x][y];
			adj[y][x] = not adj[y][x];
			deg[x] += adj[x][y];
			deg[y] += adj[x][y];
			for(int i = 0; i < n; i++) if(adj[x][i]) {
				if(not inq[i][x] and not inq[x][i]) Q.push({i, x});
				inq[i][x] = inq[x][i] = true;
			}
			for(int i = 0; i < n; i++) if(adj[y][i]) {
				if(not inq[i][x] and not inq[x][i]) Q.push({i, x});
				inq[i][x] = inq[x][i] = true;
			}
		};
		for(int i = 0; i < n; i++) if(deg[i] >= 2) {
			for(int j = 0; j < i; j++) if(deg[j] >= 2 and adj[i][j]) {
				Q.push({i, j});
			}
		}
		while(not Q.empty()){
			auto p = Q.front(); Q.pop(); 
			int u = p.first, v = p.second;
			if(adj[u][v] == 0 or deg[u] < 2 or deg[v] < 2) continue;
			bool tag = false;
			for(int x = 0; x < n; x++) if(adj[u][x] and x != u and x != v) {
				for(int y = 0; y < n; y++) if(adj[v][y] and x != y and y != u and y != v) {
					inq[u][v] = false; inq[v][u] = false;
					tag = true;
					std::vector<int> ele;
					for(int i = 0; i < n; i++) if(i != u and i != v and i != x and i != y) ele.push_back(i + 1);
					ele.resize(k - 2);
					rec.push_back(ele); rec.back().push_back(u + 1); rec.back().push_back(v + 1); 
					rec.push_back(ele); rec.back().push_back(u + 1); rec.back().push_back(x + 1);
					rec.push_back(ele); rec.back().push_back(v + 1); rec.back().push_back(y + 1);
					rec.push_back(ele); rec.back().push_back(x + 1); rec.back().push_back(y + 1);
					inv(u, x);
					inv(u, v);
					inv(v, y);
					inv(x, y);
					break;
				}
				if(tag) break;
			}
		}
		for(int u = 0; u < n; u++) if(deg[u] >= 2) {
			for(int v = 0; v < u; v++) if(deg[v] >= 2 and adj[u][v]) {
				for(int x = 0; x < n; x++) if(adj[u][x] and x != u and x != v) {
					for(int y = 0; y < n; y++) if(adj[v][y] and x != y and y != u and y != v) {
						assert(0);
					}
				}
			}
		}
	}
	int ans = 0;
	for(int i = 0; i < n; i++){
		for(int j = 0; j < n; j++){
			if(i < j) ans += adj[i][j] == 0;
			// std::cerr << adj[i][j];
		}
		// std::cerr << "\n";
	}
	report(ans);
	for(auto v : rec){
		invert(v);
	}
}