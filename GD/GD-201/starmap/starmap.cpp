#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init(int c, int t) {
    return;
}

const int N = 550;
int ans;
int g[N][N];
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    ans = n * (n - 1) / 2;
    for(int i = 1; i <= n; i ++)
        for(int j = 1; j <= n; j ++)g[i][j] = 0;
    report(ans);

    for(int i = 0; i < m; i ++)g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
    for(int i = 1; i <= n; i ++)
        for(int j = i + 1; j <= n; j ++){
            vector<int> s; s.push_back(i); s.push_back(j);
            invert(s);
        }
}
