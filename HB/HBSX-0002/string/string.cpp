#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define sz(x) (int)x.size()
using namespace std;
bool Med;

LL read() {
    LL s = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') f = (ch == '-' ? -1 : 1), ch = getchar();
    while (ch >= '0' && ch <= '9') s = (s << 1) + (s << 3) + (ch ^ 48), ch = getchar();
    return s * f;
}

template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}
template<typename T> void chkmn(T &x, T y) {x = y < x ? y : x;}

const int lim = 80, MAXL = 85;

int n, K;
char s[205];
int nxt[205], dep[205];
int lst[205][2];
int f[3005][MAXL][205][2];

struct Sta {
    short i, c, j; bool o, v;
} pre[3005][MAXL][205][2];

bool used[205][2];

struct Node {
    int d, j, o;
    friend bool operator < (const Node &x, const Node &y) {return x.d > y.d;}
};

bool chkmn2(int &x, int y) {
    if (y < x) return x = y, true;
    return false;
}

void trans(int i, int c, int j, bool o) {
    int val = f[i][c][j][o];
    if (val > 1e8) return ;
    for (int v = 0; v < 2; v++) {
        int jj = lst[j][v], cc = c + (v ? 0 : dep[j] + (j != n) - dep[jj]), oo = o || (jj == n), ii = i + cc + dep[jj] - (jj == n);
        if (ii > K) continue;
        if (chkmn2(f[ii][cc][jj][oo], val + 1)) pre[ii][cc][jj][oo] = (Sta){i, c, j, o, v};
    }
}

void back(int i, int c, int j, bool o) {
    if (!i && !j && !c && !o) return ;
    Sta p = pre[i][c][j][o];
    back(p.i, p.c, p.j, p.o), printf("%d", p.v);
}

void work() {
    n = read(), K = read();
    scanf("%s", s + 1), nxt[1] = 0, dep[0] = 0, dep[1] = 1;
    for (int i = 2, j = 0; i <= n; i++) {
        while (j && s[j + 1] != s[i]) j = nxt[j];
        nxt[i] = (j += s[j + 1] == s[i]), dep[i] = dep[nxt[i]] + 1;
    }
    lst[0][0] = lst[0][1] = 0, lst[0][s[1] - '0'] = 1;
    for (int i = 1; i <= n; i++) {
        lst[i][0] = lst[nxt[i]][0], lst[i][1] = lst[nxt[i]][1];
        if (i < n) lst[i][s[i + 1] - '0'] = i + 1;
    }
    for (int i = 0; i <= K; i++)
        for (int c = 0; c <= lim; c++)
            for (int j = 0; j <= n; j++)
                for (int o = 0; o < 2; o++) f[i][c][j][o] = 1e9;
    f[0][0][0][0] = 0;
    for (int i = 0; i <= K; i++) {
        for (int c = 0; c * (c + 1) / 2 <= i; c++) {
            for (int j = 1; j < n; j++)
                for (int o = 0; o < 2; o++) trans(i, c, j, o);
            for (int o = 0; o < 2; o++) trans(i, c, 0, o);
            trans(i, c, n, 1);
            for (int o = 0; o < 2; o++) trans(i, c, 0, o);
            trans(i, c, n, 1);
        }
    }
    int ans = 1e9; Sta p;
    for (int c = 0; c <= lim; c++)
        for (int i = 0; i <= n; i++)
            if (chkmn2(ans, f[K][c][i][1])) p = (Sta){K, c, i, 1};
    if (ans > 1e8) return printf("Impossible\n"), void();
    back(p.i, p.c, p.j, p.o), putchar('\n');
}

bool Mst;
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    // fprintf(stderr, "%.2lfMB\n", (&Med - &Mst) / 1048576.0);
    read(); int t = read();
    while (t--) work();
    return 0;
}