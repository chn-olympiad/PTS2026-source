#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int maxn = 505;
int sid, n, m, k, p;
int a[maxn][maxn], x[maxn];
int d1[maxn], d2[maxn];
void init(int c, int t) {sid = c; return;}
void heige(int x, int y, int z) {
    invert(vector<int>{x, y, z});
    d1[x] -= a[x][y] + a[x][z]; d1[y] -= a[y][x] + a[y][z]; d1[z] -= a[z][x] + a[z][y];
    a[x][y] ^= 1, a[y][x] ^= 1; a[x][z] ^= 1, a[z][x] ^= 1; a[y][z] ^= 1, a[z][y] ^= 1;
    d1[x] += a[x][y] + a[x][z]; d1[y] += a[y][x] + a[y][z]; d1[z] += a[z][x] + a[z][y];
}
void starmap(int N, int M, int K, int P, vector<int> U, vector<int> V) {
    n = N, m = M, k = K, p = P;
    for (int i = 1; i <= n; i++) d1[i] = 0, d2[i] = n - 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            a[i][j] = 0;
    for (int i = 0; i < m; i++) a[U[i]][V[i]] = a[V[i]][U[i]] = 1, d1[U[i]]++, d1[V[i]]++;
    for (int i = 1; i <= n; i++)
        if (k % 2 && d1[i] % 2 != d2[i] % 2) d2[i]--;
    int res = 0, fl = (k % 2 == 1);
    for (int i = 1; i <= n; i++) res += d2[i], fl &= (d2[i] == n - 1);
    res /= 2;
    if (k * (k - 1) / 2 % 2 == 0 && res % 2 != m % 2) {
        res--;
        if (fl) res -= 2;
    }
    report(res);
    if (k != 3) return;
    for (int i = 1; i <= n - 2; i++) {
        int x = 0;
        if (d2[i] < n - i) {
            for (int j = i + 1; j <= n; j++)
                if (d2[j] < n - i) {x = j; break;}
        }
        vector<int> d;
        for (int j = i + 1; j <= n; j++)
            if (j != x) d.push_back(j);
        if (x) d.push_back(x);
        for (int j = 0; j < d.size() - 1; j++)
            if (!a[i][d[j]]) heige(i, d[j], d[j + 1]);
        for (int j = i + 1; j <= n; j++) d2[i] -= a[i][j], d2[j] -= a[i][j];
    }
}
