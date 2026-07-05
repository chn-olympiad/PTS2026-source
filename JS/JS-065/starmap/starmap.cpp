#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef pair<int, int> PII;
const int N = 505;
int deg[N], C, mp[N][N], res;
void init(int c, int t) {
    C = c;
    return ;
}
struct node{int t1, t2, t3;};
void solve_A(int n) {
    deg[0] = 1e9;
    vector<node> ans; 
    int u = 0;
    for (int i = 1; i <= n; i ++ ) if (deg[u] > deg[i]) u = i;
    while (deg[u] < n - 2) {
        int p1, p2;
        for (int i = 1; i <= n; i ++ ) 
            if (mp[u][i] == 0 && mp[i][u] == 0) {
                p1 = i; mp[u][i] = mp[i][u] = 1; deg[i] ++ , deg[u] ++ ;
                break;
            }
        for (int i = 1; i <= n; i ++ ) 
            if (mp[u][i] == 0 && mp[i][u] == 0) {
                p2 = i; mp[u][i] = mp[i][u] = 1; deg[i] ++ , deg[u] ++ ;
                break;
            }
        if (mp[p1][p2]) mp[p1][p2] = mp[p2][p1] = 0, res += 1, deg[p1] --, deg[p2] -- ;
        else mp[p1][p2] = mp[p2][p1] = 1, res += 3, deg[p1] ++, deg[p2] ++ ;
        ans.push_back(node{u, p1, p2});
        for (int i = 1; i <= n; i ++ ) if (deg[u] > deg[i]) u = i;
    }
    report(res);
    for (auto it : ans) {
        vector<int> tmp;
        tmp.push_back(it.t1), tmp.push_back(it.t2), tmp.push_back(it.t3);
        invert(tmp);
    }
}
void solve_B(int n) {
    report(n * (n - 1) / 2);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    memset(mp, 0, sizeof mp); memset(deg, 0, sizeof deg); res = m;
    for (int i = 1; i <= n; i ++ ) mp[i][i] = 1;
    for (int i = 0; i < m; i ++ ) mp[u[i]][v[i]] = 1, mp[v[i]][u[i]] = 1, deg[v[i]] ++ , deg[u[i]] ++ ;
    if (C >= 5 && C <= 7) solve_A(n);
    else solve_B(n);
}
/*
6 1
6 1 3 20
1 2
*/