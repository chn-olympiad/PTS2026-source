#include <bits/stdc++.h>
#include "starmap.h"
#define ull unsigned long long
#define pii pair<int, int>
#define ll long long
#define pb push_back
#define fir first
#define sec second
using namespace std;

template<typename T> inline void write(T x, int f = -1) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[50], top(0);
    do Stack[++ top] = x % 10, x /= 10; while (x);
    while (top) putchar(Stack[top --] | 48);
    if (~ f) putchar(f ? '\n' : ' ');
}

const int N = 505;
int n_, k_, tim, lim, d[N];
bool f[N][N], g[N][N];

void init(int c, int t) { return ; }

void Invert(vector<int> vec, bool op = 0) {
    tim ++;
    if (tim <= lim) invert(vec);
    if (op) return ;
    for (int i : vec) for (int j : vec) if (i != j) f[i][j] ^= 1;
}

void update(int x, int y, int z) {
    d[x] += 2 - 2 * (f[x][y] + f[x][z]);
    d[y] += 2 - 2 * (f[y][x] + f[y][z]);
    d[z] += 2 - 2 * (f[z][x] + f[z][y]);
    f[x][y] ^= 1, f[y][x] ^= 1;
    f[y][z] ^= 1, f[z][y] ^= 1;
    f[z][x] ^= 1, f[x][z] ^= 1;
}

void Modify(int x, int y, int z, int w, int p, int q) {
    vector<int> A, B, C, D, E, F;
    for (int i = 1; i <= n_; i ++) {
        if (i == x || i == y || i == z || i == w || i == p || i == q) continue;
        A.pb(i), B.pb(i), C.pb(i), D.pb(i), E.pb(i), F.pb(i);
        if (A.size() == k_ - 2) break;
    }
    A.pb(x), A.pb(y), Invert(A, 1);
    B.pb(y), B.pb(z), Invert(B, 1);
    C.pb(z), C.pb(x), Invert(C, 1);
    D.pb(w), D.pb(p), Invert(D, 1);
    E.pb(p), E.pb(q), Invert(E, 1);
    F.pb(q), F.pb(w), Invert(F, 1);
    update(x, y, z), update(w, p, q);
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    n_ = n, k_= k, tim = 0, lim = p;
    fill(d + 1, d + 1 + n, n - 1);
    for (int i = 1; i <= n; i ++)
        fill(f[i] + 1, f[i] + 1 + n, 1);

    for (int i = 0; i < m; i ++) {
        d[u[i]] --, d[v[i]] --;
        f[u[i]][v[i]] = f[v[i]][u[i]] = 0;
    }

    int tot = n * (n - 1) / 2, num = 0;
    for (int i = 1; i <= n; i ++)
        num += (d[i] & 1);

    m = tot - m;

    if (k & 1) {
        if (k % 4 == 3) report(tot - num / 2);
        else if (num) report(tot - (num / 2 + ((num / 2 + m) & 1)));
        else report(m & 1 ? tot - 3 : tot);
    } else report(tot - ((m & 1) && (k % 4 == 0)));

    if (k == 2) {
        for (int i = 1; i <= n; i ++)
            for (int j = i + 1; j <= n; j ++)
                if (f[i][j]) Invert(vector<int>{i, j}, 1);
    } else if (k == 3) {
        while (true) {
            bool flag = 0;
            for (int i = 1; i <= n; i ++) {
                if (d[i] >= 2) {
                    flag = 1; vector<int> E;
                    for (int j = 1; j <= n; j ++)
                        if (i != j && f[i][j])
                            E.pb(j);
                    Invert(vector<int>{i, E[0], E[1]}, 1);
                    d[i] -= 2;
                    f[i][E[0]] = f[E[0]][i] = 0;
                    f[i][E[1]] = f[E[1]][i] = 0;
                    if (! f[E[0]][E[1]]) f[E[0]][E[1]] = f[E[1]][E[0]] = 1;
                    else d[E[0]] -= 2, d[E[1]] -= 2, f[E[0]][E[1]] = f[E[1]][E[0]] = 0;
                    break;
                }
            }
            if (! flag) break;
        }
    } else if (n <= 300 && k <= n - 4) {
        bool par = m & 1;
        if (k % 2 == 0) {
            while (true) {
                int x = 0, y = 0;
                vector<int> A;
                for (int i = 1; i <= n; i ++) {
                    if (d[i] & 1) {
                        if (! x) x = i;
                        else if (! y) y = i;
                        else if (A.size() < k - 1) A.pb(i);
                    } else if (A.size() < k - 1) A.pb(i);
                }
                if (! x) break;
                vector<int> B = A;
                A.pb(x), B.pb(y);
                Invert(A), Invert(B);
                d[x] ^= 1, d[y] ^= 1;
            }
            if (par) {
                if (k % 4 == 0) {
                    vector<int> A, B;
                    for (int i = 1; i <= k; i ++)
                        A.pb(i), B.pb(i + 1);
                    Invert(A), Invert(B);
                } else {
                    for (int i = 1; i <= k + 1; i ++) {
                        vector<int> A;
                        for (int j = 1; j <= k + 1; j ++)
                            if (i != j) A.pb(j);
                        Invert(A);
                    }
                }
            }
        }

        for (int i = 1; i <= n; i ++) {
            d[i] = 0;
            for (int j = 1; j <= n; j ++)
                d[i] += (i != j && f[i][j]);
        }

        int len = 0;
        vector<int> A, B, C;

        for (int i = 1; i <= n; i ++)
            copy(f[i] + 1, f[i] + 1 + n, g[i] + 1);
        
        while (true) {
            bool flag = 0;
            for (int i = 1; i <= n; i ++) {
                if (d[i] >= 2) {
                    flag = 1; vector<int> E;
                    for (int j = 1; j <= n; j ++)
                        if (i != j && f[i][j])
                            E.pb(j);
                    A.pb(i), B.pb(E[0]), C.pb(E[1]), len ++;
                    d[i] -= 2;
                    f[i][E[0]] = f[E[0]][i] = 0;
                    f[i][E[1]] = f[E[1]][i] = 0;
                    if (! f[E[0]][E[1]]) f[E[0]][E[1]] = f[E[1]][E[0]] = 1;
                    else d[E[0]] -= 2, d[E[1]] -= 2, f[E[0]][E[1]] = f[E[1]][E[0]] = 0;
                    break;
                }
            }
            if (! flag) break;
        }

        for (int i = 1; i <= n; i ++)
            copy(g[i] + 1, g[i] + 1 + n, f[i] + 1);
        
        m = 0;
        for (int i = 1; i <= n; i ++) {
            d[i] = 0;
            for (int j = 1; j <= n; j ++)
                d[i] += (i != j && f[i][j]);
            m += d[i];
        }

        for (int i = 1; i < len; i += 2)
            Modify(A[i - 1], B[i - 1], C[i - 1], A[i], B[i], C[i]);

        m = 0;
        for (int i = 1; i <= n; i ++)
            m += d[i];
    }
}