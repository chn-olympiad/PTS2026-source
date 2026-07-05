#include <bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define il inline
using namespace std;
const int N = 505;
bool a[N][N], vis[N];
int n, ans, fa[N], du[N];
struct Node{int x, y, z;};
vector <Node> Ans;
void dfs(int u, int lst){
    if (vis[u]){
        int x = lst;
        for (; fa[x] != u; x = fa[x]) Ans.push_back(Node{x, fa[x], u}), a[x][fa[x]] = a[fa[x]][x] = 1, vis[x] = 0;
        a[u][lst] = a[lst][u] = a[u][x] = a[x][u] = 1, vis[u] = vis[x] = 0;
        return ;
    }
    fa[u] = lst;
    for (int v = 1; v <= n; v++) if (!a[u][v] && u != v && v != lst) vis[u] = 1, dfs(v, u);
    vis[u] = 0;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    Ans.clear(), ::n = n;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) a[i][j] = 0;
    for (int i = 1; i <= n; i++) vis[i] = fa[i] = 0;
    for (int i = 0; i < m; i++) a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
    for (int i = 1; i <= n; i++) if (!vis[i]) dfs(i, 0);
    for (int i = 1; i <= n; i++) du[i] = 0;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (i != j && !a[i][j]) du[i]++;
    for (int i = 1; i <= n; i++) if (du[i] == 1 && du[fa[i]] == 2){
        int x = fa[i]; du[i] = 0;
        for (; du[fa[x]]; x = fa[x]) Ans.push_back(Node{x, fa[x], i}), a[x][fa[x]] = a[fa[x]][x] = 1, du[x] = 0;
        du[fa[x]] = 0, a[x][i] = a[i][x] = 0;
    }
    ans = 0;
    for (int i = 1; i <= n; i++) for (int j = 1; j < i; j++) ans += a[i][j];
    report(ans);
    for (Node p : Ans) invert({p.x, p.y, p.z});
}
void init(int c, int t){}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

0 1
6 1 3 15
1 2
*/