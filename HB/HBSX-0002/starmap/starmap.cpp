#include "starmap.h"
#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define sz(x) (int)x.size()
#define pb push_back
using namespace std;

template<typename T> void chkmn(T &x, T y) {x = y < x ? y : x;}
template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}

int id, print;

void init(int c, int t) {
    id = c;
    if ((8 <= id && id <= 13) || (21 <= id && id <= 25)) print = 0;
    else print = 1;
}

const int MAXN = 505;

int n, k, deg[MAXN];
bool e[MAXN][MAXN], f[MAXN][2];
int pre[MAXN][2];

void flip(int x, int y) {e[x][y] ^= 1, e[y][x] ^= 1;}

void work(vector<int> a, bool op = 1) {
    // for (int x : a) cerr << x << ' ';
    // cerr << endl;
    invert(a);
    if (!op) return ;
    for (int i = 0; i < sz(a); i++)
        for (int j = 0; j < i; j++) flip(a[i], a[j]);
}

void work4(int a, int b, int c, int d) {
    vector<int> p;
    for (int i = 1; i <= n; i++) {
        if (sz(p) == k - 2) break;
        if (i == a || i == b || i == c || i == d) continue;
        p.pb(i);
    }
    vector<int> t = p;
    t.pb(a), t.pb(b), work(t, 0);
    t = p, t.pb(b), t.pb(c), work(t, 0);
    t = p, t.pb(c), t.pb(d), work(t, 0);
    t = p, t.pb(a), t.pb(d), work(t, 0);
    flip(a, b), flip(b, c), flip(c, d), flip(a, d);
}

void work3() {
    // for (int i = 1; i <= n; i++, cerr << endl)
    //     for (int j = 1; j <= n; j++) cerr << ::e[i][j] << ' ';
    for (int i = 1; i <= n - 2; i++) {
        int lst = 0;
        for (int j = i + 1; j <= n; j++) {
            if (!e[i][j]) continue;
            if (lst) work({i, lst, j}), lst = 0;
            else lst = j;
        }
    }
}

void work() {
    // for (int i = 1; i <= n; i++, cerr << endl)
    //     for (int j = 1; j <= n; j++) cerr << e[i][j] << ' ';
    for (int i = 1; i <= n - 3; i++) {
        int lst = 0;
        for (int j = i + 1; j <= n; j++) {
            if (!e[i][j]) continue;
            int z = 0;
            if (j < n) z = n;
            else if (j == lst + 1) z = lst - 1;
            else z = lst + 1;
            if (lst) work4(i, lst, z, j), lst = 0;
            else lst = j;
        }
    }
}

void back(int x, int o, int st, int sto) {
    if (x == st && o == sto) return ;
    int y = pre[x][o]; back(y, o ^ 1, st, sto);
    int c0 = (x + k - y) / 2, c1 = k - c0;
    vector<int> p;
    for (int i = 1; i <= n; i++) {
        if (deg[i] && c1) p.pb(i), c1--, deg[i] ^= 1;
        else if (!deg[i] && c0) p.pb(i), c0--, deg[i] ^= 1;
    }
    work(p);
}

void starmap(int N, int m, int K, int p, vector<int> u, vector<int> v) {
    n = N, k = K;
    memset(e, 0, sizeof e);
    for (int i = 0; i < m; i++) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (i != j) e[i][j] ^= 1;
    int num = 0, edge = 0; vector<int> po;
    for (int i = 1; i <= n; i++) {
        int sum = 0;
        for (int j = 1; j <= n; j++) sum += e[i][j];
        num += sum & 1, edge += sum, deg[i] = sum & 1;
        if (deg[i]) po.pb(i);
    }
    edge /= 2;
    if (k & 1) {
        for (int i = 1, lst = 0; i <= n; i++) {
            if (!deg[i]) continue;
            if (lst) flip(i, lst), lst = 0;
            else lst = i;
        }
        int e = edge + (num / 2);
        if ((k * (k - 1) / 2) & 1) {
            report(n * (n - 1) / 2 - num / 2);
            if (!print) return ;
            if (e & 1) {
                vector<int> st;
                for (int i = 1; i <= k; i++) st.pb(i);
                work(st);
            }
            if (k == 3) work3();
            else work();
            return ;
        }
        if (e % 2 == 0) {
            report(n * (n - 1) / 2 - (num / 2));
            if (!print) return ;
            return work();
        }
        if (!num) {
            report(n * (n - 1) / 2 - 3);
            if (!print) return ;
            ::e[1][2] ^= 1, ::e[1][3] ^= 1, ::e[2][3] ^= 1;
            return work();
        }
        report(n * (n - 1) / 2 - (num / 2 + 1));
        if (!print) return ;
        int x = po[0], y = po[1], z = 0;
        for (int i = 1; i <= n; i++)
            if (i != x && i != y) z = i;
        ::e[x][y] ^= 1, ::e[x][z] ^= 1, ::e[y][z] ^= 1;
        return work();
    }
    memset(f, 0, sizeof f);
    int st = num % K, sto = (num / K) & 1;
    queue<pii> q;
    q.push(mkp(st, sto)), f[st][sto] = 1;
    while (!q.empty()) {
        int x = q.front().fi, o = q.front().se; q.pop();
        for (int i = 0; i <= K; i++) {
            int j = K - i;
            if (i > n - x || j > x) continue;
            int c = x - j + i;
            if (!f[c][o ^ 1]) f[c][o ^ 1] = 1, pre[c][o ^ 1] = x, q.push(mkp(c, o ^ 1));
        }
    }
    int mn = 1e9, t = (K * (K - 1) / 2) & 1, ansi = 0, anso = 0;
    for (int i = 0; i < K; i++)
        for (int o = 0; o < 2; o++) {
            if (!f[i][o]) continue;
            int e = edge + o * t + (i / 2), v;
            if (e % 2 == 0) v = i / 2;
            else v = !i ? 3 : i / 2 + 1;
            if (v < mn) mn = v, ansi = i, anso = o;
        }
    report(n * (n - 1) / 2 - mn);
    if (!print) return ;
    vector<int> tmp;
    for (int i = 1; i <= n; i++) {
        if (!deg[i]) continue;
        tmp.pb(i);
        if (sz(tmp) == K) {
            work(tmp);
            for (int x : tmp) deg[x] = 0;
            tmp.clear();
        }
    }
    // for (int i = 1; i <= n; i++, cerr << endl)
    //     for (int j = 1; j <= n; j++) cerr << e[i][j] << ' ';
    // cerr << ansi << ' ' << anso << ' ' << st << ' ' << sto << endl;
    back(ansi, anso, st, sto);
    for (int i = 1, lst = 0; i <= n; i++) {
        if (!deg[i]) continue;
        if (lst) flip(i, lst), lst = 0;
        else lst = i;
    }
    int e = edge + anso * t + (ansi / 2);
    if (e % 2 == 0) return work();
    if (!ansi) {
        ::e[1][2] ^= 1, ::e[1][3] ^= 1, ::e[2][3] ^= 1;
        return work();
    }
    po.clear();
    for (int i = 1; i <= n; i++)
        if (deg[i]) po.pb(i);
    int x = po[0], y = po[1], z = 0;
    for (int i = 1; i <= n; i++)
        if (i != x && i != y) z = i;
    ::e[x][y] ^= 1, ::e[x][z] ^= 1, ::e[y][z] ^= 1;
    return work();
}