#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
#define il inline
using namespace std;
const int N = 600005;
int a[N], f[N], pre[N], suf[N], p, du[N];
il int qry(int l, int r){ return query(l - 1, r - 1); }
vector <int> e[N], pos[N];
vector<int> perm(int n){
    for (int i = 0; i <= n + 1; i++) a[i] = -1, e[i].clear(), du[i] = f[i] = 0, pos[i].clear();
    int lst = -1; p = n;
    for (int i = 2; i <= n; i++){
        pre[i] = qry(i, n);
        if (pre[i] != lst) a[i - 1] = pre[i], lst = pre[i];
        if (!a[i - 1]){ p = i - 1; break; }
    } lst = -1;
    for (int i = n - 1; i >= p; i--){
        suf[i] = qry(1, i);
        if (suf[i] != lst) a[i + 1] = suf[i], lst = suf[i];
    } a[p] = 0;
    queue <int> q;
    for (int i = 1; i <= n; i++) if (!~a[i]){
        if (~a[i - 1] || i < p) e[i - 1].push_back(i), du[i]++;
        if (~a[i + 1] || i > p) e[i + 1].push_back(i), du[i]++;
    } else q.push(i), f[i] = a[i];
    while (!q.empty()){
        int u = q.front(); q.pop();
        for (int v : e[u]){
            f[v] = max(f[v], f[u] + 1);
            if (!(--du[v])) q.push(v);
        }
    }
    set <int> s;
    for (int i = 1; i <= n; i++) s.insert(i - 1);
    for (int i = 1; i <= n; i++) if (~a[i]) s.erase(a[i]); else pos[f[i]].push_back(i);
    for (int i = n - 1; ~i; i--) for (int j : pos[i]){
        a[j] = *s.lower_bound(f[j]);
        s.erase(a[j]);
    }
    // puts("Lre");
    // exit(0);
    vector <int> Ans;
    for (int i = 1; i <= n; i++) Ans.push_back(a[i]);//, printf ("%d ", a[i]); puts("");
    return Ans;
}
void init(int c, int t){}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

0 1
10
7 6 8 9 3 2 5 1 4 0 

*/