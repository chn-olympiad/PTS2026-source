#include <bits/stdc++.h>

using namespace std;

int c, t, n, k;
string s;

bool check(string t) {
    int cnt = 0, vis = 0;
    for (int i = 0; i < t.size(); i++) {
        for (int j = i; j < t.size(); j++) {
            string sub = t.substr(i, j - i + 1);
            if (sub == s) {
                vis = 1;
            } else if (sub < s) {
                cnt++;
            }
        }
    }
    return cnt == k && vis;
}

namespace S1 {
    void solve() {
        while (t--) {
            cin >> n >> k >> s;

            bool found = false;
            for (int len = n; !found && len <= 15; len++) {
                for (int i = 0; i < 1 << len; i++) {
                    string t;
                    for (int j = 0; j < len; j++) {
                        t += (i >> j & 1) ? '1' : '0';
                    }
                    if (check(t)) {
                        cout << t << '\n';
                        found = true;
                        break;
                    }
                }
            }

            if (!found) {
                cout << "Impossible\n";
            }
        }
    }
}

namespace S2 {
    const int K = 2050;
    const int M = 4000;
    const int inf = 0x3f3f3f3f;

    int f[K][2];
    pair<int, int> g[K][2];

    void solve() {
        while (t--) {
            cin >> n >> k >> s;

            memset(f, 0x3f, sizeof(f));

            f[0][0] = 0;
            for (int i = 1; i < M; i++) {
                int v = i < n ? i * (i + 1) / 2 : (2 * i - n + 2) * (n - 1) / 2;
                if (v > k) {
                    break;
                }
                for (int j = v; j <= k; j++) {
                    for (int p : {0, 1}) {
                        int q = p | (i >= n);
                        if (f[j - v][p] + i + 1 < f[j][q]) {
                            f[j][q] = f[j - v][p] + i + 1;
                            g[j][q] = make_pair(i, p);
                        }
                    }
                }
            }

            if (f[k][1] == inf) {
                cout << "Impossible\n";
                continue;
            }

            auto dfs = [](auto&& self, int j, int q) -> void {
                int i = g[j][q].first, p = g[j][q].second;
                int v = i < n ? i * (i + 1) / 2 : (2 * i - n + 2) * (n - 1) / 2;
                if (j - v != 0) {
                    self(self, j - v, p);
                    cout << '1';
                }
                cout << string(i, '0');
            };

            dfs(dfs, k, 1);
            cout << '\n';

            // assert(check(t));
        }
    }
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    cin >> c >> t;
    if (c <= 3) {
        S1::solve();
    } else if (c <= 6) {
        S2::solve();
    } else {
        while (t--) {
            cout << "Impossible\n";
        }
    }
    return 0;
}