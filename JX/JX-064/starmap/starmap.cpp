#include "starmap.h"
#include <bits/stdc++.h>
#define pb push_back
using namespace std;
const int N = 510;
int ans;
vector<vector<int> > res;
bool ok[N][N];
void init(int c, int t) {
    return;
}
void dfs(int now, int mx, int n, int k, vector<vector<int> > d) {
    if (now > mx) return;
    for (int s = 0; s < (1 << n); s++) {
        if (__builtin_popcount(s) != k) continue;
        vector<int> v;
        for (int i = 0; i < n; i++)
            if ((s >> i) & 1) v.pb(i);
        for (int i = 0; i < k; i++)
            for (int j = i + 1; j < k; j++)
                ok[v[i]][v[j]] = ok[v[j]][v[i]] = ok[v[i]][v[j]] ^ 1;
        int cnt = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (ok[i][j]) cnt++;
        if (cnt > ans) {
            res.clear(), ans = cnt;
            for (auto x : d) res.pb(x);
            res.pb(v);
        }
        d.pb(v);
        dfs(now + 1, mx, n, k, d);
        for (int i = 0; i < k; i++)
            for (int j = i + 1; j < k; j++)
                ok[v[i]][v[j]] = ok[v[j]][v[i]] = ok[v[i]][v[j]] ^ 1;
    }
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) ok[i][j] = 0;
    for (int i = 0; i < m; i++) ok[u[i] - 1][v[i] - 1] = ok[v[i] - 1][v[i] - 1] = 1;
    ans = 0, res.clear(), dfs(1, p, n, k, vector<vector<int> >{});
    report(ans);
    int len = res.size();
    for (int i = 0; i < len; i++)
        for (int j = 0; j < k; j++) res[i][j]++;
    for (auto x : res) invert(x);
}
