#include <bits/stdc++.h>

using std::cin;
using std::cout;
using std::cerr;

using i64 = long long;

int n, k;
std::string s;

void solve1() {
    cin >> n >> k >> s;
    for (int i = n; i <= 15; i++) {
        for (int j = 0; j < 1 << i; j++) {
            std::string t;
            for (int o = 0; o < i; o++) t += char(48 + (j >> o & 1));
            bool ok = false;
            for (int o = 0; o <= i - n; o++) {
                std::string tmp;
                for (int p = o; p < o + n; p++) tmp += t[p];
                if (tmp == s) {
                    ok = true;
                    break;
                }
            }
            if (!ok) continue;
            int cnt = 0;
            for (int o = 0; o < i; o++) {
                std::string tmp;
                for (int p = o; p < i; p++) {
                    tmp += t[p];
                    cnt += tmp < s;
                }
            }
            if (cnt == k) {
                cout << t << "\n";
                return;
            }
        }
    }
    cout << "Impossible\n";
}

const int K = 2020;

bool fl[K][K];
int pre[K][K];

void solve2() {
    memset(fl, 0, sizeof(fl));
    memset(pre, 0, sizeof(pre));
    cin >> n >> k >> s;
    if (n == 1) return cout << "Impossible\n", void();
    auto calc = [&](int l, int r) {
        int len = r - l + 1;
        if (len < n) return len * (len + 1) >> 1;
        return ((n - 1) * n >> 1) + (n - 1) * (len - n);
    };
    for (int i = n, val = calc(1, n); val <= k; val = calc(1, ++i)) fl[i][val] = 1;
    for (int i = n + 1; i < K; i++) {
        for (int j = 0; j < K; j++) {
            for (int o = i; o >= n + 1; o--) {
                int val = calc(o, i);
                if (val > j) break;
                if (fl[o - 1][j - val]) {
                    fl[i][j] = true;
                    pre[i][j] = o - 1;
                }
            }
        }
    }
    for (int i = n; i < K; i++) if (fl[i][k]) {
        std::string ans;
        int p = i, val = k;
        while (p) {
            for (int j = 0; j < p - pre[p][val]; j++) ans += '0';
            ans += '1';
            int np = pre[p][val];
            int nv = val - calc(pre[p][val] + 1, p);
            p = np, val = nv;
            // cerr << p << "\n";
        }
        ans.pop_back();
        cout << ans << "\n";
        return;
    }
    cout << "Impossible\n";
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    while (T--) {
        if (c <= 3) solve1();
        else if (c <= 6) solve2();
    }
}

/*

4 1
3 7
000

*/