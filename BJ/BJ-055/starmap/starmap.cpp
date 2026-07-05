#include "starmap.h"
#include<vector>
#include<cstring>
#include<iostream>

using namespace std;

void init(int c, int t) {
    return;
}

int N, lm, K, f[505][505];

vector<vector<int> > ops;

void Invert(vector<int> x) {
    // for(int y : x) cout << y << ' '; cout << '\n';
    invert(x);
}

void opa() {
    for(vector<int>& x : ops) for(int &y : x) y++;
    if(ops.size() <= lm) for(vector<int> x : ops) Invert(x);
    ops.clear();
}

inline void op(vector<int> g) {
    ops.push_back(g);
    for(int u : g) for(int v : g) if(u != v) f[u][v] ^= 1;
}

void op1(int u) {
    // cout << "op1 " << u << '\n';
    vector<int> g;
    int t = K;
    for(int i = 0; i < N; i++) {
        if(i != u) {
            g.push_back(i);
            // cout << "use " << i << '\n';
            t--;
            if(t == 0) break;
        }
    }
    op(g);
}
void opk() {
    // cout << "opk " << K << '\n';
    for(int i = 0; i < K + 1; i++) op1(i);
}

void op2(int u, int v) {
    // cout << "op2 " << u << ' ' << v << '\n';
    vector<int> g;
    int t = K - 1;
    for(int i = 0; i < N; i++) {
        if(i != u & i != v) {
            g.push_back(i);
            // cout << "use " << i << '\n';
            t--;
            if(t == 0) break;
        }
    }
    g.push_back(u);
    op(g);
    g.pop_back();
    g.push_back(v);
    op(g);
}

void op4(int u, int v, int w, int x) {
    if(K == 3) return ops.push_back(vector<int>{u, v, w}), ops.push_back(vector<int>{u, x, w}), void();

    vector<int> g;
    int t = K - 2;
    for(int i = 0; i < N; i++) {
        if(i != u & i != v && i != w && i != x) {
            g.push_back(i);
            t--;
            if(t == 0) break;
        }
    }
#define op ops.push_back
    g.push_back(u); g.push_back(v); op(g); g.pop_back(); g.push_back(x); op(g); g.pop_back(); g.pop_back();
    g.push_back(w); g.push_back(v); op(g); g.pop_back(); g.push_back(x); op(g); g.pop_back(); g.pop_back();
#undef op
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    ::lm = p;
    ::N = n;
    ::K = k;
    memset(f, 0, sizeof(f));
    vector<int> deg(n, 0);
    for(int &x : u) x--;
    for(int &x : v) x--;
    for(int x : u) deg[x]++;
    for(int x : v) deg[x]++;
    for(int i = 0; i < m; i++) f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
    int res = n * (n - 1), dm = (res / 2) - m, c = 0;
    vector<int> cn;
    for(int i = 0; i < n; i++) {
        if(k % 2 == 1 && (deg[i] % 2 != (n - 1) % 2)) res--, c++;
        else if(deg[i] % 2 != (n - 1) % 2) cn.push_back(i);
    }
    for(int i = 0; i < cn.size(); i += 2) op2(cn[i], cn[i + 1]);
    if(k % 2 == 0 && dm % 2 == 1) {
        if(k % 4 == 0) op2(0, 1), res -= 2;
        else opk();
    }
    if(k % 2 == 1 && dm % 2 != (c / 2) % 2) {
        if(k % 4 == 1) {
            if(c) res -= 2;
            else res -= 6;
        }
        else op1(0);
    }
    report(res / 2);

    // cout << "Init..\n";

    int lft = n;
    vector<int> vis(n, 0);
    while(lft > 3) {
        for(int i = 0; i < n; i++) {
            if(lft <= 3) break;
            if(vis[i]) continue;
            deg[i] = 0;
            for(int j = 0; j < n; j++) if(!vis[j]) deg[i] += f[i][j];
            if(deg[i] % 2 == (lft - 1) % 2) {
                vis[i] = 1;
                // cout << "clear " << i << endl;
                lft--;
                vector<int> tu;
                for(int j = 0; j < n; j++) if(!f[i][j] && !vis[j]) tu.push_back(j);
                for(int j = 0; j < tu.size(); j += 2) {
                    int k = 0, x = tu[j], y = tu[j + 1];
                    while(vis[k] || k == i || k == x || k == y) k++;
                    op4(i, x, k, y);
                    f[i][x] ^= 1; f[i][y] ^= 1; f[k][x] ^= 1; f[k][y] ^= 1;
                    f[x][i] ^= 1; f[y][i] ^= 1; f[x][k] ^= 1; f[y][k] ^= 1;
                }
            }
        }
        if(lft <= 3) break;
        for(int i = 0; i < n; i++) {
            if(vis[i]) continue;
            vis[i] = 1;
            lft--;
            vector<int> tu;
            for(int j = 0; j < n; j++) if(!f[i][j] && !vis[j]) tu.push_back(j);
            for(int j = 0; j + 1 < tu.size(); j += 2) {
                int k = 0, x = tu[j], y = tu[j + 1];
                while(vis[k] || k == i || k == x || k == y) k++;
                op4(i, x, k, y);
                f[i][x] ^= 1; f[i][y] ^= 1; f[k][x] ^= 1; f[k][y] ^= 1;
                f[x][i] ^= 1; f[y][i] ^= 1; f[x][k] ^= 1; f[y][k] ^= 1;
            }
            break;
        }
    }

    // int z = 0;
    // for(int i = 0; i < n; i++) {
    //     for(int j = i + 1; j < n; j++) {
    //         if(!f[i][j]) cout << i << ' ' << j << '\n', z++;
    //     }
    // }

    // cout << n * (n - 1) / 2 << ' ' << z << endl;

    opa();
}
