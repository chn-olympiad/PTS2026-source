#include <bits/stdc++.h>
#include "starmap.h"
#define rep(i, l, r) for (int i = l; i <= (r); ++i)
#define req(i, l, r) for (int i = l; i < (r); ++i)
#define per(i, r, l) for (int i = r; i >= (l); --i)
#define qer(i, r, l) for (int i = r; i > (l); --i)
#define eb emplace_back
#define pb push_back
using namespace std;
using ll = long long;
using pii = pair<int, int>;
const int N = 20;
bool e[N][N];
void init(int c, int t) {
	return;
}
vector<vector<int>> vn, res;
int ans = 0;
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	// req(i, 0, m) e[u[i]][v[i]] = e[v[i][u[i]] = true;
	// dfs(0);
	report(m);
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
g++ template_grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
ulimit -s 256000000
*/