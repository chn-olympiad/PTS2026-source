#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
using uint = unsigned int; using ll = long long; using ull = unsigned long long; using ld = long double;
using pii = pair<int, int>; using pll = pair<ll, ll>;
void fileIO(const string &s) { freopen((s + ".in").c_str(), "r", stdin); freopen((s + ".out").c_str(), "w", stdout); }
int test_id, test_case = 1;

void init(int c, int t) {
    test_id = c, test_case = t;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    auto solve_k_equal_3 = [&]() -> void {
        vector<vector<bool> > G(n, vector<bool>(n));
        for(int i = 0; i < m; i++) {
            int x = u[i] - 1, y = v[i] - 1;
            G[x][y] = G[y][x] = true;
        }
        vector<vector<int> > opt;
        int ans = m;
        auto upd = [&](int x, int y) -> void {
            if(G[x][y] == false) G[x][y] = G[y][x] = true, ans++;
            else G[x][y] = G[y][x] = false, ans--;
        };
        for(int x = 0; x < n; x++) {
            for(int y = x + 1; y < n; y++) {
                for(int z = y + 1; z < n; z++) {
                    // assert(G[x][y] )
                    int sum = G[x][y] + G[y][z] + G[x][z];
                    if(sum <= 1) {
                        opt.emplace_back(vector<int>{ x, y, z });
                        upd(x, y), upd(y, z), upd(x, z);
                    }
                }
            }
        }
        report(ans);
        for(auto &op : opt) for(auto &x : op) x++;
        for(const auto &op : opt) invert(op);
    };
    auto brute = [&]() -> void {
        vector<vector<bool> > G(n, vector<bool>(n));
        for(int i = 0; i < m; i++) {
            int x = u[i] - 1, y = v[i] - 1;
            G[x][y] = G[y][x] = true;
        }
        
        vector<int> vec(k);
        vector<vector<int> > S;
        auto dfs = [&](auto &&dfs, int i, int val) -> void {
            vec[i] = val;
            if(i == k - 1) {
                S.emplace_back(vec);
                return;
            }
            for(int v = val + 1; v <= n - k + i; v++) dfs(dfs, i + 1, v);
        };
        for(int v = 0; v <= n - k; v++) dfs(dfs, 0, v);

        int ans = m;
        vector<vector<int> > opt;
        for(auto s : S) {
            int cnt_t = 0, cnt_f = 0;
            for(int i = 0; i < k; i++) {
                for(int j = i + 1; j < k; j++) {
                    int x = s[i], y = s[j];
                    if(G[x][y] == true) cnt_t++;
                    else cnt_f++;
                }
            }
            if(cnt_f <= cnt_t) continue;
            ans -= cnt_t, ans += cnt_f;
            for(int i = 0; i < k; i++) {
                for(int j = i + 1; j < k; j++) {
                    int x = s[i], y = s[j];
                    G[x][y] = !G[x][y];
                    G[y][x] = !G[y][x];
                }
            }
            opt.emplace_back(s);
        }
        report(ans);
        for(auto &op : opt) for(auto &x : op) x++;
        for(auto op : opt) invert(op);
    };
    if(k == 3) solve_k_equal_3();
    else brute();
    // report(6);
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}