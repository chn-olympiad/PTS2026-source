#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N = 21;
bool a[N][N];
int n, m, k, p, mx, now, tim;
vector<int> s[N], res[N];
void dfs(int);
void dfs2(int x, int t){
    if (x==k){
        int lst = now;
        for (int i=0;i<k;++i){
            for (int j=i+1;j<k;++j) {
                if (a[s[t][i]][s[t][j]]) --now;
                else ++now;
                a[s[t][i]][s[t][j]] ^= 1;
            }
        }
        if (lst<now) dfs(t+1);
        for (int i=0;i<k;++i)
            for (int j=i+1;j<k;++j) 
                a[s[t][i]][s[t][j]] ^= 1;
        now = lst;
        return;
    }
    for (int i=x?s[t][x-1]+1:1;i<=n;++i){
        s[t][x] = i;
        dfs2(x+1, t);
    }
}
void dfs(int t){
    if (now>mx){
        mx = now, tim = t-1;
        for (int i=1;i<t;++i) res[i] = s[i];
    }
    if (t>p) return;
    s[t].resize(k);
    dfs2(0, t);
}
void starmap(int _n, int _m, int _k, int _p, std::vector<int> u,
    std::vector<int> v) {
    n = _n, m = _m, k = _k, p = _p;
    memset(a, 0, sizeof(a));
    for (int i=0;i<m;++i) a[u[i]][v[i]] = 1;
    now = m;
    mx = tim = 0;
    dfs(1);
    report(mx);
    for (int i=1;i<=tim;++i) invert(res[i]);
}