#include <bits/stdc++.h>
#define int long long
#define For(i, x, y) for (int i = (x); i <= (y); i++)
#define rep(i, x, y) for (int i = (x); i >= (y); i--)
#define pb emplace_back
using namespace std;
using vi = vector<int>;
const int N = 505, V = 2005, INF = 1e18;
int _, T;
int n, k;
int a[N], b[N];
int calc(int m) {
    bool ok = 0;
    For (i, 1, m - n + 1) {
        bool flag = 1;
        For (j, i, i + n - 1) flag &= (b[j] == a[j - i + 1]);
        if (flag) {
            ok = 1; break;
        }
    } 
    if (!ok) return 0;
    int c = 0;
    For (i, 1, m) {
        For (j, i, m) {
            if (j - i >= n) {
                break;
            }
            if (b[j] > a[j - i + 1]) {
                break;
            }
            if (b[j] < a[j - i + 1]) {
                c += m - j + 1;
                break;
            }
            if (j - i + 1 < n) c++;
        }
    }
    return c;
}
void solve1() {
    For (m, n, 15) {
        For (s, 0, (1 << m) - 1) {
            For (i, 0, m - 1) b[i + 1] = (s >> i) & 1;
            bool ok = 0;
            For (i, 1, m - n + 1) {
                bool flag = 1;
                For (j, i, i + n - 1) flag &= (b[j] == a[j - i + 1]);
                if (flag) {
                    ok = 1; break;
                }
            } 
            if (!ok) continue;
            int c = 0;
            For (i, 1, m) {
                For (j, i, m) {
                    if (j - i >= n) {
                        break;
                    }
                    if (b[j] > a[j - i + 1]) {
                        break;
                    }
                    if (b[j] < a[j - i + 1]) {
                        c += m - j + 1;
                        break;
                    }
                    if (j - i + 1 < n) c++;
                }
            }
            if (c == k) {
                For (i, 1, m) cout << b[i];
                cout << '\n';
                return;
            }
        }
    }
    cout << "Impossible\n";
    return;
}
int w[V], f[V], lst[V], val[V];
void solve2() {
    if (n == 1) {
        cout << "Impossible\n";
        return;
    }
    For (i, 1, n) b[i] = a[i];
    if (calc(n) > k) {
        cout << "Impossible\n";
        return;        
    } 
    w[1] = 1;
    For (i, 2, k) {
        w[i] = w[i - 1] + min(i, n - 1);
    }
    For (i, 1, k) val[i] = 0;
    For (i, 1, k) {
        if (w[i] > k) {
            break;
        }
        val[w[i]] = i + 1;
    }
    f[0] = 0;
    For (i, 1, w[n] - 1) f[i] = INF;
    For (i, w[n], k) {
        f[i] = INF;
        For (j, 1, i) {
            if (val[j] && f[i - j] + val[j] < f[i]) {
                lst[i] = j; f[i] = f[i - j] + val[j]; 
            }
        }
    }
    if (f[k] == INF) {
        cout << "Impossible\n";
        return;
    }
    int m = 0;
    int now = k;
    while (now) {
        For (i, m + 1, m + val[lst[now]] - 1) b[i] = 0;
        m += val[lst[now]]; 
        b[m] = 1;
        now -= lst[now];
    }
    m--;
    assert(m == f[k] - 1);
    // assert(calc(m) == k);
    For (i, 1, m) cout << b[i];
    cout << '\n';
    return;
}
void Main() {
    string s; cin >> s;
    cout << s.size() << '\n';
    return;
}
signed main() {
    freopen("string3.ans", "r", stdin);
    freopen("check.ans", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    // cin >> _ >> T;
    T = 5;
    while (T--) Main();
    return 0;
}