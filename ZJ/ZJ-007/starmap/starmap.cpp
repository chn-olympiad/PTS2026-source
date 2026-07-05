#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define pr pair<int, int>
#define pb push_back
#define mid (l + r) / 2
#define ls num << 1
#define rs num << 1 | 1

const int N = 505;

int p[N][N], d[N];

int type;

void init(int c, int t) {
    type = c;
    return;
}

void solve1(int n) {
    if (n == 3) {
        if (p[1][2] + p[1][3] + p[2][3] < 2) invert({1, 2, 3});
        return;
    }
    vector<int> dot;
    for (int i = 1; i < n; i++) if (!p[i][n]) dot.pb(i);
    while (dot.size() > 1) {
        int x = dot.back();
        dot.pop_back();
        int y = dot.back();
        dot.pop_back();
        p[x][n] = 1;
        p[y][n] = 1;
        p[y][x] ^= 1;
        invert({y, x, n});
    }
    if (!dot.empty() && !(d[dot[0]] & 1)) {
        int x = 0;
        for (int i = 1; i < n; i++) if (p[i][n] && (d[i] & 1)) x = i;
        int y = dot[0];
        if (x > y) swap(x, y);
        p[x][n] ^= 1;
        p[y][n] ^= 1;
        p[x][y] ^= 1;
        invert({x, y, n});
        dot.pop_back();
    }
    for (int i = 1; i < n; i++) if (!p[i][n]) d[i] ^= 1;
    solve1(n - 1);
}

int nn, kk;

vector<vector<int>> ans;

void upd(int d1, int d2, int d3, int d4) {
    vector<int> dot;
    for (int i = 1; i <= nn; i++) {
        if (i == d1) continue;
        if (i == d2) continue;
        if (i == d3) continue;
        if (i == d4) continue;
        dot.pb(i);
        if (dot.size() == kk - 2) break;
    }
    // assert(dot.size() == kk - 2);
    ans.pb(dot);
    ans.back().pb(d1);
    ans.back().pb(d2);
    // assert(ans.back().size() == kk);
    ans.pb(dot);
    ans.back().pb(d2);
    ans.back().pb(d3);
    // assert(ans.back().size() == kk);
    ans.pb(dot);
    ans.back().pb(d3);
    ans.back().pb(d4);
    // assert(ans.back().size() == kk);
    ans.pb(dot);
    ans.back().pb(d1);
    ans.back().pb(d4);
    // assert(ans.back().size() == kk);
    // cerr << " ??? " << d1 << ' ' << d2 << ' ' << d3 << ' ' << d4 << endl;
    p[d1][d2] ^= 1;
    p[d2][d1] ^= 1;
    p[d2][d3] ^= 1;
    p[d3][d2] ^= 1;
    p[d3][d4] ^= 1;
    p[d4][d3] ^= 1;
    p[d1][d4] ^= 1;
    p[d4][d1] ^= 1;
}

void solve2(int n) {
    // cerr << " ?? " << n << endl;
    if (n == 4) {
        auto calc = [&]() -> int {
            int ans = 0;
            for (int i = 1; i < 4; i++) for (int j = i + 1; j <= 4; j++) ans += p[i][j];
            return ans;
        };
        vector<int> id(4, 0), res(4, 0);
        auto Upd = [&]() -> void {
            for (int i = 0; i < 4; i++) {
                int x = id[i], y = id[(i + 1) % 4];
                if (x > y) swap(x, y);
                p[x][y] ^= 1;
            }
        };
        for (int i = 0; i < 4; i++) id[i] = i + 1;
        int now = calc();
        do {
            Upd();
            int Now = calc();
            Upd();
            if (Now > now) {
                now = Now;
                res = id;
            }
        } while(next_permutation(id.begin(), id.end()));
        cerr << " ?? " << now << endl;
        if (res[0]) upd(res[0], res[1], res[2], res[3]);
        for (int i = 1; i < 4; i++) for (int j = i + 1; j <= 4; j++) if (p[i][j]) cerr << " ??? " << i << ' ' << j << endl;
        return;
    }
    vector<int> dot;
    for (int i = 1; i < n; i++) if (!p[i][n]) dot.pb(i);
    // if (n == 15) for (int i = n + 1; i <= nn; i++) if (!p[n][i]) cerr << 1 << endl;
    // cerr << " ?? " << dot.size() << endl;
    while (!dot.empty()) {
        int x = dot.back();
        dot.pop_back();
        int y = dot.back();
        dot.pop_back();
        int t = 1;
        while (t == x || t == y) t++;
        upd(x, t, y, n);
    }
    // cerr << " ?? " << p[15][n] << endl;
    solve2(n - 1);
}

void print(int lim) {
    int Ans = 0;
    for (int i = 1; i < nn; i++) for (int j = i + 1; j <= nn; j++) Ans += p[i][j];
    report(Ans);
    for (auto u : ans) {
        // int tot = 0;
        // for (auto x : u) for (auto y : u) if (x == y) tot++;
        // assert(u.size() == kk);
        // assert(tot == u.size());
        invert(u);
    }
}

int vis[N];
unordered_map<int, int> f, G;
int id[N][N];

void starmap(int n, int m, int k, int P, vector<int> u, vector<int> v) {
    nn = n, kk = k;
    for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) p[i][j] = 0;
    for (int i = 1; i <= n; i++) d[i] = n - 1;
    for (int i = 0; i < m; i++) p[u[i]][v[i]] = 1, d[u[i]]--, d[v[i]]--;
    if (k == 2) {
        report(n * (n - 1) / 2);
        for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) if (!p[i][j]) invert({i, j});
        return;
    }
    if (k == 3) {
        int ans = n * (n - 1);
        for (int i = 1; i <= n; i++) ans -= d[i] & 1;
        report(ans / 2);
        solve1(n);
        return;
    }
    if (type < 3) {
        unordered_map<int, int> ().swap(f);
        unordered_map<int, int> ().swap(G);
        int tot = 0, S = 0;
        for (int i = 1; i < n; i++) for (int j = i + 1; j <= n; j++) {
            id[i][j] = tot++;
            S |= p[i][j] << id[i][j];
        }
        vector<int> to;
        for (int i = 0; i < (1 << n); i++) {
            if (__builtin_popcount(i) == k) {
                int T = 0;
                for (int x = 0; x < n; x++) {
                    if (!((i >> x) & 1)) continue;
                    for (int y = x + 1; y < n; y++) {
                        if (!((i >> y) & 1)) continue;
                        T |= 1 << id[x + 1][y + 1];
                    }
                }
                to.pb(T);
                G[T] = i;
            }
        }
        f[S] = 0;
        queue<int> q;
        q.push(S);
        int ans = S, res = 0;
        while (!q.empty()) {
            int ro = q.front();
            q.pop();
            if (__builtin_popcount(ro) > res) {
                res = __builtin_popcount(ro);
                ans = ro;
            }
            for (auto u : to) {
                int To = ro ^ u;
                if (!f.count(To)) f[To] = f[ro] + 1, q.push(To);
            }
        }
        vector<int> dududu;
        report(res);
        res = f[ans];
        while (res--) {
            for (auto u : to) if (f[ans ^ u] == res) {
                dududu.pb(u);
                ans ^= u;
                break;
            }
        }
        for (auto u : dududu) {
            int S = G[u];
            vector<int> dot;
            for (int i = 0; i < n; i++) if ((S >> i) & 1) dot.pb(i + 1);
            invert(dot);
        }
        return;
    }
    vector<vector<int>> ().swap(ans);
    if (!(k & 1)) {
        vector<int> dot;
        for (int i = n; i >= 1; i--) if (d[i] & 1) dot.pb(i);
        int lim = min(2 * k, n - k);
        while (dot.size()) {
            vector<int> Dot;
            int Min = min(lim, (int)dot.size());
            for (int j = 0; j < Min; j++) Dot.pb(dot.back()), dot.pop_back();
            for (int i = 1; i <= n; i++) vis[i] = 0;
            for (auto u : Dot) vis[u] = 1, d[u] ^= 1;
            int res = k - Dot.size() / 2;
            vector<int> dd;
            for (int i = 1; i <= n; i++) if (!vis[i] && res) res--, dd.pb(i);
            ans.pb(dd);
            for (int i = 0; i < Dot.size() / 2; i++) ans.back().pb(Dot[i]);
            for (auto x : ans.back()) for (auto y : ans.back()) if (x < y) p[x][y] ^= 1;
            // assert(ans.back().size() == k);
            ans.pb(dd);
            for (int i = Dot.size() / 2; i < Dot.size(); i++) ans.back().pb(Dot[i]);
            for (auto x : ans.back()) for (auto y : ans.back()) if (x < y) p[x][y] ^= 1;
            // assert(ans.back().size() == k);
        }
    }
    // cerr << 4 << endl;
    solve2(n);
    print(P);
}