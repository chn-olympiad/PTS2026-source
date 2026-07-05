#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N = 550;

int c, T, n, m, K, P;
int g[N][N], s[N], top;

void init(int c, int t) {
    // freopen("starmap4.in", "r", stdin);
    return;
}

void starmap(int n, int m, int K, int P, std::vector<int> U, std::vector<int> V) {
    // freopen("starmap6.in", "r", stdin);
        memset(g, 0, sizeof(g));
        for (int i = 1; i <= m; i++) {
            int u = U[i - 1], v = V[i - 1]; 
            g[u][v] = g[v][u] = 1;
        }
        if (K % 2 == 0) {
            if ((K * (K - 1) / 2) % 2 == 0) {
                if ((n * (n - 1) / 2 - m) % 2 == 1)
                    report(n * (n - 1) / 2 - 1);
                else
                    report(n * (n - 1) / 2);
            } else {
                report(n * (n - 1) / 2);
            }
        } else {
            int res = 0;
            for (int i = 1; i <= n; i++) {
                int num = 0;
                for  (int j = 1; j <= n; j++) {
                    if (g[i][j]) num++;
                }
                if ((n - 1 - num) % 2 == 1) res++;
                // if (cnt == 9) {
                //     cout << "num = " << num << " res = " << res << endl;
                // }
            }
            if ((K * (K - 1) / 2) % 2 == 1)
                report(n * (n - 1) / 2 - res / 2);
            else {
                if ((n * (n - 1) / 2 - res / 2 - m) % 2 == 1)
                    report(n * (n - 1) / 2 - res / 2 - 1 - (res == 0) * 2);
                else   
                    report(n * (n - 1) / 2 - res / 2);
            }
        }
        if (K == 3) {
            for (int i = 1; i <= n; i++) {
                top = 0;
                for (int j = 1; j <= n; j++) {
                    if (j == i) continue;
                    if (g[i][j] == 0) s[++top] = j;
                }
                for (int j = 1; j + 1 <= top; j += 2) {
                    vector<int> a;
                    a.push_back(i);
                    a.push_back(s[j]);
                    a.push_back(s[j + 1]);
                    invert(a);
                    g[i][s[j]] ^= 1; g[s[j]][i] ^= 1;
                    g[i][s[j + 1]] ^= 1; g[s[j + 1]][i] ^= 1;
                    g[s[j]][s[j + 1]] ^= 1; g[s[j + 1]][s[j]] ^= 1;
                }
            }
        }
        // cout << "cnt = " << ++cnt << endl;
        // cout << "n = " << n << " m = " << m << " K = " << K << endl;
}