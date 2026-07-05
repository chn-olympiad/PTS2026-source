#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;
using ull = unsigned long long;

const int kn = 210, kk = 3010, bd = 5e6, suf = 200, ksuf = suf + 1;
int n, k;
string s;
int fail[kn], nxt[kn][2], w[kn][2][2];

bool ok[ksuf][kn][kk][2];
int mn[ksuf][kn][kk];

struct HashTable {
    static const int n = 1 << 23, kn = n + 10;
    ull key[kn];
    int siz;

    void init() {
        memset(key, -1, sizeof(key));
        siz = 0;
    }

    bool insert(int i, int j, int k, int l) {
        ull x = (((ull)i * (n + 1) + j) * (::k + 1) + k) * 2 + l;
        ull h = __builtin_bswap64(x * ((ull)1e18 + 7243)) & (n - 1);
        while (key[h] != -1 && key[h] != x)
            h = h == n - 1 ? 0 : h + 1;
        if (key[h] == -1) {
            key[h] = x;
            ++siz;
            return true;
        }
        return false;
    }

    int size() {
        return siz;
    }
} vis;

string cur;

bool dfs(int i, int j, int k, bool l) {
    if (i <= suf && !ok[i][j][k][l])
        return false;
    if (mn[min(i, suf)][j][k] > ::k)
        return false;
    if (!i) {
        cout << cur << "\n";
        return true;
    }
    if (sz(vis) > bd)
        return false;
    if (i > suf && !vis.insert(i, j, k, l))
        return false;
    rep (c, 0, 1) {
        int nj = nxt[j][c];
        int nk = k + w[j][c][0] + w[j][c][1] * i;
        cur += (char)(c + '0');
        if (nk <= ::k && dfs(i - 1, nj, nk, l || nj == n))
            return true;
        cur.pop_back();
    }
    return false;
}

void proc() {
    cin >> n >> k >> s;
    s = " " + s;
    for (int i = 2, j = 0; i <= n; ++i) {
        while (j && s[i] != s[j + 1])
            j = fail[j];
        if (s[i] == s[j + 1])
            ++j;
        fail[i] = j;
    }
    memset(w, 0, sizeof(w));
    rep (i, 0, n)
        rep (c, 0, 1) {
            int j = i;
            while (j && s[j + 1] != c + '0')
                j = fail[j];
            if (s[j + 1] == c + '0')
                ++j;
            nxt[i][c] = j;
            for (int j = i;; j = fail[j]) {
                if (j < n) {
                    if (s[j + 1] == c + '0')
                        w[i][c][0] += (j + 1 < n);
                    else
                        w[i][c][1] += (s[j + 1] > c + '0');
                }
                if (!j)
                    break;
            }
        }
    memset(ok, false, sizeof(ok));
    rep (j, 0, n) {
        ok[0][j][k][1] = true;
        rep (k, 0, ::k)
            mn[0][j][k] = k;
    }
    rep (i, 1, suf)
        rep (j, 0, n)
            rep (k, 0, ::k) {
                mn[i][j][k] = ::k + 1;
                rep (c, 0, 1) {
                    int nj = nxt[j][c];
                    int nk = k + w[j][c][0] + w[j][c][1] * i;
                    if (nk > ::k)
                        continue;
                    rep (l, 0, 1)
                        ok[i][j][k][l] |= ok[i - 1][nj][nk][l || nj == n];
                    mn[i][j][k] = min(mn[i][j][k], mn[i - 1][nj][nk]);
                }
            }
    cur.clear(), cur.reserve(1e4);
    vis.init();
    for (int i = 1; i < (int)1e6 && sz(vis) <= bd; ++i)
        if (dfs(i, 0, 0, false)) {
            cerr << sz(vis) << "\n";
            return;
        }
    cout << "Impossible\n";
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c, t;
    cin >> c >> t;
    while (t--)
        proc();
}