#include <bits/stdc++.h>

using namespace std;

bool Mbe;

const int B1 = 2005, B2 = 2005;

int c, T, n, k, f[B1][B2][2];
pair<int, bool> g[B1][B2][2];
string s, ans;

bool C0() {
    for (char c : s) {
        if (c == '1') return 0;
    }
    return 1;
}

bool Check(int bs, int bt, int ls, int lt) {
    for (int i = 0, j = ls - 1, b; j < lt; i++, j++) {
        b = (bt >> i) & ((1 << j + 1) - 1);
        if (b == bs) return 1;
    }
    return 0;
}

int W(int x, int r = 0) {
    for (int i = 1; i < n; i++) {
        if (x - i + 1 <= 0) break;
        r += x - i + 1;
    }
    return r;
}

void Record(int i, int j, int k, int x, int a, int b) {
    if (f[i][j][k] > x) {
        f[i][j][k] = x;
        g[i][j][k] = {a, b};
    }
}

void Print(int i, int j, int k) {
    if (i == 0) return;
    int nj = g[i][j][k].first, nk = g[i][j][k].second;
    if (j != nj) {
        ans += '1';
        for (int _ = 1; _ <= i; _++) {
            ans += '0';
        }
    }
    Print(i - 1, nj, nk);
}

void Solve() {
    cin >> n >> k >> s;
    if (C0()) {
        for (int i = 0; i < B1; i++) {
            for (int j = 0; j <= k; j++) {
                for (int k : {0, 1}) {
                    f[i][j][k] = 1e9, g[i][j][k] = {-1, -1};
                }
            }
        }
        f[0][0][0] = 0;
        for (int i = 1, w; i < B1; i++) {
            w = W(i);
            for (int j = 0; j <= k; j++) {
                Record(i, j, 0, f[i - 1][j][0], j, 0);
                Record(i, j, 1, f[i - 1][j][1], j, 1);
            }
            for (int j = w; j <= k; j++) {
                Record(i, j, 0, f[i - 1][j - w][0] + i + 1, j - w, 0);
                Record(i, j, 1, f[i - 1][j - w][1] + i + 1, j - w, 1);
                if (i >= n) Record(i, j, 1, f[i - 1][j - w][0] + i + 1, j - w, 0);
            }
        }
        if (f[B1 - 1][k][1] == 1e9) {
            cout << "Impossible\n";
            return;
        }
        Print(B1 - 1, k, 1);
        cout << ans.substr(1) << '\n';
    } else if (n <= 15) {
        int bs = 0;
        for (int i = 0; i < s.size(); i++) {
            bs += s[i] - '0' << i;
        }
        for (int len = n; len <= 15; len++) {
            for (int bt = 0; bt < 1 << len; bt++) {
                if (Check(bs, bt, s.size(), len)) {
                    int cnt = 0;
                    for (int i = 0; i < len; i++) {
                        for (int j = i, os, ot; ; j++) {
                            ot = j < len ? (bt >> j & 1) : -1;
                            os = j - i + 1 <= n ? (bs >> j - i & 1) : -1;
                            if (ot < os) {
                                cnt += len - 1 - j + 1;
                                break;
                            } else if (ot > os) {
                                break;
                            }
                            cnt += j - i + 1 < n;
                            if (j - i + 1 > 20) break;
                        }
                    }
                    if (cnt == k) {
                        for (int i = 0; i < len; i++) {
                            cout << (bt & 1), bt >>= 1;
                        }
                        cout << '\n';
                        return;
                    }
                }
            }
        }
        cout << "Impossible\n";
    }
}

void Clear() {
    ans = "";
}

bool Med;

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    // freopen("//home//noilinux//day1//string//string1.in", "r", stdin);
    ios::sync_with_stdio(0), cin.tie(0);
    // cerr << (&Med - &Mbe) / 1024. / 1024. << "MB\n";
    for (cin >> c >> T; T; T--, Clear()) {
        Solve();
    }
	return 0;
}

// ulimit -s 102400 && g++ -std=c++14 -O2 -static -o string string.cpp && time ./string