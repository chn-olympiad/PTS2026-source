#include "starmap.h"
#include "bits/stdc++.h"
int C;
void init(int c, int t) { C = c; return; }

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (C <= 4) {
        std::vector<int> S;
        for (int i = 0; i < (1 << n); i++)
            if (__builtin_popcount(i) == k) S.push_back(i);
        std::vector<std::vector<int>> a(n, std::vector<int>(n));
        for (int i = 0; i < m; i++) {
            u[i]--, v[i]--;
            a[u[i]][v[i]] = 1;
            a[v[i]][u[i]] = 1;
        }
        std::vector<std::vector<int>> inv;
        while (p--) {
            int mn = 0x3f3f3f3f, p = 0;
            for (int A : S) {
                int sum = 0;
                for (int i = 0; i < n; i++) {
                    if (!((A >> i) & 1)) continue;
                    for (int j = i + 1; j < n; j++) {
                        if (!((A >> j) & 1)) continue;
                        sum += a[i][j];
                    }
                }
                if (sum < mn) {
                    mn = sum;
                    p = A;
                }
            }
            if (2 * mn >= k * (k - 1) / 2) break;
            std::vector<int> res;
            for (int i = 0; i < n; i++)
                if ((p >> i) & 1) res.push_back(i + 1);
            for (int i = 0; i < n; i++) {
                if (!((p >> i) & 1)) continue;
                for (int j = 0; j < n; j++) {
                    if (!((p >> j) & 1)) continue;
                    a[i][j] ^= 1;
                }
            }
            inv.push_back(res);
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                ans += a[i][j];
            }
        }
        report(ans);
        for (const auto& i : inv) {
            invert(i);
        }
    } else {
        report(n * (n - 1) / 2);
    }
}