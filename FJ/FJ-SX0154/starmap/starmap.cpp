#include <bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define inf 2147483647 //9223372036854775807
using namespace std;

int vis[503][503];

void init(int c, int t) {
	return;
}
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v) {
	for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) vis[i][j] = 0;
	vector <vector <int> > ans;
	for(int i = 0; i < m; i++) 
		vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
	for(int i = 1; i <= n; i++) for(int j = 1; j < i; j++) {
		for(int q = 1; q < j; q++) {
			int t = vis[i][j] + vis[i][q] + vis[j][q];
			if(!p) break;
			if(t) continue;
			p--;
			vector <int> res; 
			res.push_back(i), res.push_back(j), res.push_back(q);
			ans.push_back(res);
			vis[i][j] = vis[i][q] = vis[j][q] = 1;
			// cout << "[1]" << q << ' ' << j << ' ' << i << '\n';
			m += 3;
		}
	}
	for(int i = 1; i <= n; i++) for(int j = 1; j < i; j++) {
		for(int q = 1; q < j; q++) {
			int t = vis[i][j] + vis[i][q] + vis[j][q];
			if(!p) break;
			if(t > 1) continue;
			p--;
			vector <int> res;
			res.push_back(i), res.push_back(j), res.push_back(q);
			ans.push_back(res);
			vis[i][j] ^= 1, vis[i][q] ^= 1, vis[j][q] ^= 1;
			// cout << "[2]" << q << ' ' << j << ' ' << i << '\n';
			if(t) m += 1;
			else m += 3;
		}
	}
	report(m);
	for(auto it : ans) invert(it);
}
/*

g++ grader.cpp starmap.cpp -o t -std=gnu++14 -O2 -static

0 1
6 1 3 20
1 2

*/