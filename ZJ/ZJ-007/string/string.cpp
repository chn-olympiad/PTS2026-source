#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pr pair<int, int>
#define pb push_back
#define mid (l + r) / 2
#define ls num << 1
#define rs num << 1 | 1

inline int read() {
    int x = 0, m = 1;
    char ch = getchar();
    while (!isdigit(ch)) {
        if (ch == '-') m = -1;
        ch = getchar();
    }
    while (isdigit(ch)) {
        x = x * 10 + ch - 48;
        ch = getchar();
    }
    return x * m;
}

inline void write(int x) {
    if (x < 0) {
        putchar('-');
        write(-x);
        return;
    }
    if (x >= 10) write(x / 10);
    putchar(x % 10 + '0');
}

#define Pr pair<pr, pr>

const int N = 205, M = 3005, K = 6005;

int a[N], bd[N], nxt[N][2], to[N][2], To[N][2];
bitset<M> f[K][N][2];
vector<pr> v[N];
int Ans[K];

void solve() {
    int n = read(), k = read();
    for (int i = 1; i <= n; i++) {
        char ch = getchar();
        while (!isdigit(ch)) ch = getchar();
        a[i] = ch - '0';
    }
    bd[1] = 0;
    for (int i = 2, j = 0; i <= n; i++) {
        while (j && a[j + 1] != a[i]) j = bd[j];
        if (a[j + 1] == a[i]) bd[i] = ++j;
        else bd[i] = 0;
    }
    nxt[0][0] = nxt[0][1] = 0;
    nxt[0][a[1]] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < 2; j++) nxt[i][j] = nxt[bd[i]][j];
        if (i < n) nxt[i][a[i + 1]] = i + 1;
    }
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j < 2; j++) {
            int x = i, w = 0, w0 = 0;
            while (x) {
                if (x < n && a[x + 1] > j) w++;
                if (x + 1 < n && a[x + 1] == j) w0++;
                x = bd[x];
            }
            if (a[1] > j) w++;
            if (n > 1 && a[1] == j) w0++;
            v[nxt[i][j]].pb({i, j});
            to[i][j] = w;
            To[i][j] = w0;
        }
    }
    for (int i = 0; i <= n; i++) {
        f[0][i][0].reset();
        f[0][i][1].reset();
        f[0][i][i == n][0] = 1;
    }
    int ans = -1;
    for (int i = 0; i <= 6000; i++) {
        for (int j = 0; j <= n; j++) {
            f[i + 1][j][0].reset();
            f[i + 1][j][1].reset();
        }
        for (int j = 0; j <= n; j++) {
            for (int z = 0; z < 2; z++) {
                for (auto [x, y] : v[j]) f[i + 1][x][z | (x == n)] |= (f[i][j][z] << ((i + 1) * to[x][y] + To[x][y]));
            }
        }
        if (f[i][0][1][k]) {
            ans = i;
            break;
        }
    }
    for (int i = 0; i <= n; i++) vector<pr> ().swap(v[i]);
    if (ans == -1) puts("Impossible");
    else {
        int pos = 0, now = 1, s = k;
        for (int i = ans; i > 0; i--) {
            Ans[i] = -1;
            for (int j = 0; j < 2; j++) {
                int w = i * to[pos][j] + To[pos][j];
                if (s >= w && f[i - 1][nxt[pos][j]][now][s - w]) {
                    s -= w;
                    pos = nxt[pos][j];
                    Ans[i] = j;
                    break;
                }
                else if (s >= w && now && pos == n && f[i - 1][nxt[pos][j]][0][s - w]) {
                    s -= w;
                    pos = nxt[pos][j];
                    now = 0;
                    Ans[i] = j;
                    break;
                }
            }
        }
        reverse(Ans + 1, Ans + ans + 1);
        for (int i = 1; i <= ans; i++) write(Ans[i]);
        putchar('\n');
    }
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int zysAKIOI = read(), t = read();
    while (t--) solve();
}