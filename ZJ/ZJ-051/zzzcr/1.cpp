#include <bits/stdc++.h>
using namespace std;

#define file(name) freopen(#name".in", "r", stdin), freopen(#name".out", "w", stdout)
#define _f(i, a, b) for(int i = a; i <= b; ++i)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int K = 2e3 + 5, inf = 0x3f3f3f3f;

bool chkmin(int &x, int y) {
    if(y < x) return x = y, 1;
    return 0;
} 

int c, tt, n, k, f[K], op[K];
int g[K * K / 2], op2[K * K / 2];
string s;

void solve() {
    cin >> n >> k >> s;
    if(c >= 1 && c <= 3) {
        _f(len, n, 15) {
            _f(i, 0, (1 << len) - 1) {
                bool flg = 0;
                int cnt = 0;
                string t = "";
                _f(j, 0, len - 1) t.push_back((i >> j & 1) ? '1' : '0');
                _f(l, 0, len - 1) _f(r, l, len - 1) {
                    if(t.substr(l, r - l + 1) < s) ++cnt;
                    else if(t.substr(l, r - l + 1) == s) flg = 1;
                }
                if(flg && cnt == k) {
                    cout << t << '\n';
                    return ;
                }
            }
        }
        cout << "Impossible\n";
        return ;
    }
    if(c >= 4 && c <= 6) {
        if(n == 1) {
            cout << "Impossible\n";
            return ;
        }
        memset(f, 0x3f, sizeof f);
        f[0] = 0;
        _f(i, 1, n - 1) {
            _f(j, i * (i + 1) / 2, k) if(chkmin(f[j], f[j - i * (i + 1) / 2] + i + 1)) {
                op[j] = i;
            }
        }
        int posi = -1, posc = -1, cm = -1, l = (n + 2) * (n - 1) / 2, ret = inf;
        _f(c, 1, k / l) {
            _f(i, 0, k - c * l) {
                if((k - i - c * l) % (n - 1) == 0) {
                    int cost = f[i] + c * n + c + (k - i - c * l) / (n - 1);
                    if(cost < ret) {
                        ret = cost, posi = i, posc = c;
                        cm = (k - i - c * l) / (n - 1);
                    }
                }
            }
        }
        if(posi == -1) cout << "Impossible\n";
        else {
            _f(i, 1, n + cm) cout << 0;
            _f(i, 1, posc - 1) {
                cout << 1;
                _f(i, 1, n) cout << 0;
            }
            int now = posi;
            while(now) {
                cout << 1;
                _f(i, 1, op[now]) cout << 0;
                now -= op[now] * (op[now] + 1) / 2;
            }
            cout << '\n';
        }
        return ;
    }
    if(c >= 7 && c <= 9) {
        memset(g, 0x3f, sizeof g);
        g[0] = 0;
        _f(i, 1, k + 1) {
            _f(j, i * (i + 1) / 2, k * (k + 1) / 2) {
                if(chkmin(g[j], g[j - i * (i + 1) / 2] + n + i)) {
                    op2[j] = i;
                }
            }
        }
        // cerr << op2[1] << '\n';
        // cerr << g[2] << '\n';
        _f(len, 1, k) {
            if(len * (len + 1) / 2 - k <= 0) continue;
            int t = len * (len + 1) / 2 - k;
            cout << tt << ' ' << t << ' ' << g[t] << '\n';
            if(g[t] <= len + 1) {
                cout << len << '\n';
                return ;
            }
        }
        cout << "Impossible\n";
        return ;
    }
}

signed main() {
    file(1);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> c >> tt;
    while(tt--)
    solve();
    return 0;
}