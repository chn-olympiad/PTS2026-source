#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<queue>
#include<map>
#include<set>
#include<bitset>
#include<algorithm>
// #define int long long
#define fopen(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout);
#define pii pair<int, int>
#define fi first
#define se second

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;

int cid;

int n, m, a[305], b[305], s[305], ep, f[3][305][305][3], g[305][305][3];

int F[205], *G;

void print() {
    cout << "Yes\n";
    for(int i = 0; i < n - m; i++) cout << "1 "; cout <<'\n';
}

bool checkA() {
    // for(int i = 1; i <= m; i++) cout << b[i] << ' '; cout << " with ep=" << ep << endl;
    memset(g, 0, sizeof(g));
    g[0][0][0] = 1;
    for(int i = 1; i <= m; i++) {
        for(int j = 1; j <= n; j++) {
            for(int k = j - 1; k >= 0; k--) {
                if((s[j] ^ s[k]) == b[i]) {
                    if(i <= ep && (j - k) % 3 == 2) {
                        g[i][j][0] |= g[i - 1][k][0];
                    }
                    if(i > ep && (j - k) % 3 == 1) {
                        if(j - k == 1) g[i][j][1] |= g[i - 1][k][1], g[i][j][1] |= g[i - 1][k][0];
                        else g[i][j][0] |= g[i - 1][k][0], g[i][j][2] |= g[i - 1][k][2], g[i][j][2] |= g[i - 1][k][1];
                    }
                }
            }
        }
    }
    if(g[m][n][0] || g[m][n][1] || g[m][n][2]) return true;
    return false;
}

#define g f[l]

bool checkB() {
    memset(f, 0, sizeof(f));
    for(int l = 0; l <= n; l++) f[l % 3][0][l][0] = 1;

    for(int l = 0; l <= 2; l++) {
        for(int i = 1; i <= m; i++) {
            for(int j = l + 1; j <= n; j++) {
                for(int k = j - 1 - (i <= ep); k >= l; k -= 3) {
                    // if(ep == 1 && b[1] == 3 && l == 2 && i == )
                    if((s[j] ^ s[k]) == b[i]) {
                        if(i <= ep) {
                            g[i][j][0] |= g[i - 1][k][0];
                        }
                        else {
                            if(j - k == 1) g[i][j][1] |= g[i - 1][k][1], g[i][j][1] |= g[i - 1][k][0];
                            else g[i][j][0] |= g[i - 1][k][0], g[i][j][2] |= g[i - 1][k][2], g[i][j][2] |= g[i - 1][k][1];
                        }
                    }
                }
            }
        }
        for(int r = l + m - 1; r <= n; r++) {
            if((n - r) % 3 == (l + 1) % 3) {
                if(g[m - 1][r][0] || g[m - 1][r][1] || g[m - 1][r][2]) {
                    return true;
                }
            }
        }
    }
    return false;
}

#undef g

bool check() {
    if(checkA()) return print(), true;
    if(checkB()) return print(), true;
    return false;
}

void work() {
    cin >> n >> m;
    int xa = 0, xb = 0;
    for(int i = 1; i <= n; i++) cin >> a[i], xa ^= a[i], s[i] = s[i - 1] ^ a[i];
    for(int i = 1; i <= m; i++) cin >> b[i], xb ^= b[i];
    if(n < m || xa != xb) return cout << "No\n", void();

#define f F
#define g G
#define s st

    g = f + 100;

    if(cid <= 2 && cid != 0) {
        memset(f, 0, sizeof(f));

        for(int s = 0; s < (1 << (n - m)); s++) {
            int l = 1, r = n;
            for(int j = 1; j <= n; j++) g[j] = a[j];
            for(int j = 0; j < n - m; j++) {
                if((s >> j) & 1) {
                    g[r + 1] = g[l] ^ g[l + 1];
                    l += 2, r++;
                }
                else {
                    g[l - 1] = g[r] ^ g[r - 1];
                    l--, r -= 2;
                }
            }
            int flg = 1;
            for(int t = 0; t < m; t++) {
                if(g[l + t] != b[1 + t]) {
                    flg = 0;
                    break;
                }
            }
            if(flg) {
                cout << "Yes\n";
                for(int j = 0; j < n - m; j++) {
                    cout << 2 - ((s >> j) & 1) << ' ';
                }
                cout << '\n';
                return ;
            }
        }
        cout << "No\n";
        return ;
    }
    else if(cid == 3) {
        cout << "Yes\n";
        for(int j = 0; j < n - m; j++) cout << "1 "; cout << '\n';
        return ;
    }

#undef f
#undef g
#undef s

    ep = 0;
    for(int T = 1; T <= m; T++) {
        for(int i = m; i >= 2; i--) swap(b[i], b[i - 1]);
        ep++;
        ep %= m;
        if(check()) return ;
    }

    ep = 0;
    reverse(a + 1, a + n + 1);
    for(int i = 1; i <= n; i++) s[i] = s[i - 1] ^ a[i];
    reverse(b + 1, b + m + 1);

    // exit(0);

    for(int T = 1; T <= m; T++) {
        for(int i = m; i >= 2; i--) swap(b[i], b[i - 1]);
        ep++;
        ep %= m;
        if(check()) return ;
    }

    cout << "No\n";
}

signed main() {
    // int st = clock();
    fopen("night");
    ios::sync_with_stdio(false); cin.tie(0);
    int _; cin >> cid >> _; while(_--) work();
    // cerr << (1.0 * (clock() - st)) / CLOCKS_PER_SEC << endl;
}