#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
using ll= long long;
void init(int c, int t) {
    return;
}
const int N=8,M=N*(N-1)/2;
int e[N][N],dj[1<<N];
vector<int> g[1<<M];
inline void ae(int u,int v) {
	g[u].push_back(v),g[v].push_back(u);
}
int dis[1<<M],frm[1<<M];
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
	
}

