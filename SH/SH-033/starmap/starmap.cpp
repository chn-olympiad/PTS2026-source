#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 505;
void init(int c, int t) {return;}
int n, k, a[N][N], deg[N], cur[N], vis[N * N], st[N], tp;
vector<pair<int, int>> e[N];
inline void upd(int u, int v) {a[u][v] ^= 1, a[v][u] ^= 1;}
void dfs(int u) {
    for (int &i = cur[u]; i < e[u].size(); i++) {
        int v = e[u][i].first, id = e[u][i].second;
        if (vis[id]) continue; vis[id] = 1;
        dfs(v), st[++tp] = u;
    }
}
void work(int a, int b) {
    vector<int> s; int t = 0;
    for (int i = 1; i <= n && t < k - 1; i++) if (i != a && i != b) ++t, s.push_back(i);
    s.push_back(a), invert(s);
    s.pop_back(), s.push_back(b), invert(s);
    for (int i = 0; i < s.size() - 1; i++) upd(s[i], a), upd(s[i], b);
}
void alter(int a, int b, int c, int d) {
    vector<int> s; int t = 0;
    for (int i = 1; i <= n && t < k - 2; i++) if (i != a && i != b && i != c && i != d) s.push_back(i), ++t;
    if (a != b) s.push_back(a), s.push_back(b), invert(s);
    if (b != c) s[s.size() - 2] = b, s[s.size() - 1] = c, invert(s);
    if (c != d) s[s.size() - 2] = c, s[s.size() - 1] = d, invert(s);
    if (a != d) s[s.size() - 2] = d, s[s.size() - 1] = a, invert(s);
}
void starmap(int n_, int m, int k_, int p, vector<int> u, vector<int> v) {
    n = n_, k = k_;
    for (int i = 1; i <= n; i++) deg[i] = cur[i] = 0, e[i].clear();
    for (int i = 1; i <= n * n; i++) vis[i] = 0;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) a[i][j] = 0;
    for (int i = 0; i < m; i++) a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
    for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) if (!a[i][j]) ++deg[i], ++deg[j];
    m = n * (n - 1) / 2 - m;
    int cnt = 0, ans = 0, f1 = k & 1, f2 = !((k * (k - 1) / 2) & 1);
    vector<int> odd;
    for (int i = 1; i <= n; i++) if (deg[i] & 1) ++cnt, odd.push_back(i);
    if (f1 && f2) {
        for (int i = 0; i < odd.size() / 2; i++) {
            int u = odd[2 * i], v = odd[2 * i + 1];
            upd(u, v), ++m;
        }
        if (m & 1) {
            if (cnt >= 4) {
                ans = cnt / 2 + 1;
                upd(odd[0], odd[1]), upd(odd[1], odd[2]), upd(odd[2], odd[0]);
            } else if (cnt == 2) {
                ans = cnt / 2 + 1;
                int p = 1; while (deg[p] & 1) ++p;
                upd(odd[0], odd[1]), upd(odd[1], p), upd(odd[0], p);
            } else {
                ans = 3;
                upd(1, 2), upd(2, 3), upd(1, 3);
            }
        } else ans = cnt / 2;
    } else if (f1) {
        ans = cnt / 2;
        for (int i = 0; i < odd.size() / 2; i++) {
            int u = odd[2 * i], v = odd[2 * i + 1];
            upd(u, v);
        }
    } else if (f2) {
        ans = (m & 1);
        if (m & 1) upd(1, 2);
    }
    report(n * (n - 1) / 2 - ans);
    if (m & 1) {
        vector<int> s;
        for (int i = 1; i <= k; i++) s.push_back(i);
        invert(s);
        for (int i = 1; i <= k; i++) for (int j = i + 1; j <= k; j++) upd(i, j);
    }
    if (k == 3) {
        m = 0;
        for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) if (!a[i][j]) e[i].push_back({j, ++m}), e[j].push_back({i, m});
        tp = 0; st[++tp] = 1; dfs(1);
        for (int i = 1; i < tp - 1; i++) {
            int a = st[i], b = st[i + 1], c = st[i + 2];
            if (a == b) continue;
            if (a == c) {++i; continue;}
            vector<int> s; s.push_back(a), s.push_back(b), s.push_back(c); invert(s);
            st[i + 1] = st[i];
        }
        return;
    }
    for (int i = 1; i <= n; i++) deg[i] = 0; odd.clear();
    for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) if (!a[i][j]) ++deg[i], ++deg[j];
    for (int i = 1; i <= n; i++) if (deg[i] & 1) odd.push_back(i);
    for (int i = 0; i < odd.size() / 2; i++) work(odd[2 * i], odd[2 * i + 1]);
    m = 0;
    for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) if (!a[i][j]) e[i].push_back({j, ++m}), e[j].push_back({i, m});
    tp = 0, st[++tp] = 1; dfs(1);
    for (int i = 1; i < tp - 2; ) {
        int a = st[i], b = st[i + 1], c = st[i + 2], d = st[i + 3];
        if (a == b) {++i; continue;}
        if (a != d) st[i + 2] = st[i], i += 2, alter(a, b, c, d);
        else if (i < tp - 3 && st[i + 1] != st[i + 4]) a = st[i + 4], st[i + 3] = st[i + 1], st[i + 2] = st[i], i += 2, alter(b, c, d, a);
        else swap(st[i + 2], st[i + 3]), i += 2;
    }
}