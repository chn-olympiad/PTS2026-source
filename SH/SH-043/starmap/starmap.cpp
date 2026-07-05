#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 505;
int _, a[N][N], d[N];

//void report(int c) { cout << c << '\n'; }

//void invert(vector<int> s) { for (int x : s) cout << x << ' '; cout << '\n'; }

void init(int c, int t) {
    _ = c;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    memset(a, 0, sizeof a), memset(d, 0, sizeof d);
    for (int i = 0; i < m; i++) {
        int x = u[i], y = v[i];
        a[x][y] = a[y][x] = 1, d[x]++, d[y]++;
    }
    int res = 0;
    for (int i = 1; i <= n; i++)
        res += d[i] + (n - 1 - d[i]) / (k - 1) * (k - 1);
    report(res >> 1);
    if (_ > 7 || _ < 5) return;
    while (1) {
        int k = 1;
        while (k <= n && d[k] >= n - 2)
            k++;
        if (k == n + 1) break;
        int x = 0, y = 0;
        for (int i = 1; i <= n; i++) {
            if (i == k || a[i][k]) continue;
            if (!x) x = i;
            else {
                y = i;
                break;
            }
        }
        a[k][x] = a[k][y] = a[x][k] = a[y][k] = 1;
        d[k] += 2, d[x]++, d[y]++;
        if (a[x][y])
            a[x][y] = a[y][x] = 0, d[x]--, d[y]--;
        else
            a[x][y] = a[y][x] = 1, d[x]++, d[y]++;
        invert({ k, x, y });
    }
}

//int main() { return 0; }
