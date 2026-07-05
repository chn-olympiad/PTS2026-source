#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

typedef long long lnt;

const int N = 507;

int Tid;

void init(int c, int) {
    Tid = c;
    return;
}

int e[N][N];

//namespace u1 {
//    int d[N][N];
//    
//    const int C = 200;
//    
//    typedef bitset<C> bit;
//    
//    struct Base {
//        bit a[C];
//        
//        void ins(bit x) {
//            for (int i = idx; i >= 1; -- i) {
//                if (x.tset(i)) {
//                    if (a[i].any()) {
//                        x ^= a[i];
//                    } else {
//                        a[i] = x;
//                    }
//                }
//            }
//        }
//        
//        int qry(bit x) {
//            for (int i = idx; i >= 1; -- i) {
//                if (x.tset(i)) {
//                    if (a[i].any()) {
//                        x ^= a[i];
//                    } else {
//                        a[i] = x;
//                    }
//                }
//            }
//        }
//        
//        void clear() {
//            for (int i = 1; i <= idx; ++ i) {
//                a[i].clear();
//            }
//        }
//    }
//    
//    void solve() {
//        int idx = 0;
//        for (int i = 1; i <= n; ++ i) {
//            for (int j = 1; j < i; ++ j) {
//                d[i][j] = d[j][i] = ++ idx;
//            }
//        }
//    }
//}

void starmap(int n, int m, int k, int p,
    vector<int> eu,
    vector<int> ev
) {
    memset(e, 0, sizeof(e));
    for (int i = 0; i < m; ++ i) {
        e[eu[i]][ev[i]] = 1;
        e[ev[i]][eu[i]] = 1;
    }
    if (k == 3) {
        vector<vector<int>> ans;
        auto push = [&](int x, int y, int z) {
            e[x][y] ^= 1;
            e[y][x] ^= 1;
            e[y][z] ^= 1;
            e[z][y] ^= 1;
            e[x][z] ^= 1;
            e[z][x] ^= 1;
            ans.emplace_back(vector<int>({ x, y, z }));
        };
        for (int i = 1; i < n; ++ i) {
            for (int j = 1; j < i; ++ j) {
                if (!e[i][j]) {
                    push(i, j, n);
                }
            }
        }
        for (int i = 1, j = 0; i < n; ++ i) {
            if (!e[i][n]) {
                if (j) {
                    push(i, j, n);
                    j = 0;
                } else {
                    j = i;
                }
            }
        }
        int cnt = 0;
        for (int i = 1; i <= n; ++ i) {
            for (int j = 1; j < i; ++ j) {
                cnt += e[i][j];
            }
        }
        report(cnt);
        for (auto const &i : ans) {
            invert(i);
        }
        return;
    }
    //if (n <= 18) {
    //    u1::solve();
    //    return;
    //}
}