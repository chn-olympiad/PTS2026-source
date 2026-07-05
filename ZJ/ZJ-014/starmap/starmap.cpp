#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 505;
void init(int c, int t) {
    return;
}
bool G[N][N], cG[N][N];
int cnt[N], cntt[N];
vector<vector<int> > ans;
void cz(vector<int> p) {
    ans.emplace_back(p);
    for (int i = 0; i < p.size(); ++i) for (int j = i + 1; j < p.size(); ++j) G[p[i]][p[j]] ^= 1, G[p[j]][p[i]] ^= 1;
}
mt19937 rnd(time(0));
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ans.clear();
    // cerr << n << ' ' << k << '\n';
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) if (i != j) G[i][j] = 1;
        cnt[i] = n - 1;
    }
    for (int i = 0; i < m; ++i) G[u[i]][v[i]] = 0, G[v[i]][u[i]] = 0, --cnt[u[i]], --cnt[v[i]];
    for (int i = 1; i <= n; ++i) {
        cntt[i] = cnt[i];
        for (int j = 1; j <= n; ++j) cG[i][j] = G[i][j];
    }
    if (k == 3) {
        for (int i = 1; i <= n; ++i) {
            vector<int> nd;
            for (int j = 1; j <= n; ++j) if (G[i][j]) nd.emplace_back(j);
            for (int j = 0; j + 1 < nd.size(); j += 2) cz(vector<int>{i, nd[j], nd[j + 1]});
        }
    }
    else {
        int pres = -1; vector<vector<int> > pans;
        int kk = k * (k - 1) / 2;
        vector<int> oo;
        for (int S = 0; S < (1 << n); ++S) if (__builtin_popcount(S) == k) oo.emplace_back(S);
        for (int T = 0; T < 100; ++T) {
            while (1) {
                bool ok = 0; int cnt = 0;
                while (1) {
                    if ((++cnt) >= 10000) break;
                    int S = oo[rnd() % oo.size()];
                    vector<int> nd;
                    for (int i = 0; i < n; ++i) if (S >> i & 1) nd.emplace_back(i + 1);
                    int sm = 0;
                    for (int x : nd) for (int y : nd) if (x < y) sm += G[x][y];
                    if (sm * 2 > kk) {
                        cz(nd);
                        ok = 1;
                        break;
                    }
                }
                if (!ok) break;
            }
            int res = 0;
            for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) res += G[i][j];
            if (res > pres) {
                pres = res;
                pans = ans;
            }
            res = 0, ans.clear();
            for (int i = 1; i <= n; ++i) {
                cnt[i] = cntt[i];
                for (int j = 1; j <= n; ++j) G[i][j] = cG[i][j];
            }
        }
        report(n * (n - 1) / 2 - pres / 2);
        for (auto x : pans) invert(x);
        return;
    }
    int res = 0;
    for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) res += G[i][j];
    report(n * (n - 1) / 2 - res / 2);
    for (auto x : ans) invert(x);
}
