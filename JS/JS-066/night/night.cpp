#include <bits/stdc++.h>
#define int long long
using namespace std;
bool Mbeg;
const int N(255);
int n, m, a[N], b[N];
namespace C12 {
    int aa[64];
    void solve() {
        int up = 1 << (n - m);
        for (int i = 0; i < up; i++) {
            int l = n+1, r = 2*n;
            for (int j = 1; j <= n; j++) aa[j+n] = a[j];
            for (int j = 0; j < n - m; j++) {
                if ((i >> j) & 1) {
                    aa[l - 1] = aa[r] ^ aa[r - 1];
                    l--, r -= 2;
                } else {
                    aa[r + 1] = aa[l] ^ aa[l + 1];
                    l += 2, r++;
                }
            }
            bool f = 1;
            for (int j = 1; f && j <= m; j++) f &= b[j] == aa[j + l - 1];
            if (f) {
                cout << "Yes\n";
                for (int j = 0; j < n - m; j++) {
                    cout << ((i >> j) & 1) + 1 << ' ';
                }
                cout << '\n';
                return;
            }
        }
        cout << "No\n";
        return;
    }
}
namespace C3 {
    void solve() {
        int ans = 0;
        for (int i = 1; i <= n; i++) ans ^= a[i];
        if (ans == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i < n; i++) cout << "1 ";
            cout << '\n';
        }
    }
}
namespace C46 {
    int qzh[N];
    void solve() {
        for (int i = 1; i <= n; i++) qzh[i] = qzh[i - 1] ^ a[i];
        for (int i = 3 - n % 3; i <= n; i += 3) {
            for (int j = 1; j <= i; j++) {
                if ((i - j + 1) % 3 == 0) continue;
                int aa = qzh[i] ^ qzh[j - 1];
                if (aa == b[1]) {
                    cout << "Yes\n";
                    //todo
                    for (int i = 1; i <= n - m; i++) cout << "1 ";
                    cout << '\n';
                    return;
                }
            }
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 4 - n % 3; j <= i; j += 3) {
                if ((i - j + 1) % 3 != 0) continue;
                if (i % 3 == (3 - n % 3) % 3) continue;
                int aa = qzh[i] ^ qzh[j - 1];
                if (aa == b[2]) {
                    cout << "Yes\n";
                    //todo
                    for (int i = 1; i <= n - m; i++) cout << "1 ";
                    cout << '\n';
                    return;
                }
            }
        }
        cout << "No\n";
    }
}
namespace baoli {
    int aa[64], vis[1 << 18];
    void solve() {
        memset(vis, 0, sizeof vis);
        int up = 1 << (n - m);
        for (int i = 0; i < up; i++) {
            int l = n+1, r = 2*n;
            for (int j = 1; j <= n; j++) aa[j+n] = a[j];
            for (int j = 0; j < n - m; j++) {
                if ((i >> j) & 1) {
                    aa[l - 1] = aa[r] ^ aa[r - 1];
                    l--, r -= 2;
                } else {
                    aa[r + 1] = aa[l] ^ aa[l + 1];
                    l += 2, r++;
                }
            }
            vis[aa[l]] = 1;
        }
        for (int i = 0; i < (1 << n); i++) {
            if (vis[i]) {
                cout << bitset<18>(i) << '\n';
            }
        }
        return;
    }
}
void work(int kase, int tid) {
    cin >> n >> m;
    if (kase >= 0) {
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        int y1 = 0, y2 = 0;
        for (int i = 1; i <= n; i++) y1 ^= a[i];
        for (int i = 1; i <= m; i++) y2 ^= b[i];
        if (y1 != y2) return cout << "No\n", void();
    } else {
        for (int i = 1; i <= n; i++) a[i] = 1 << i - 1;
        baoli::solve();
    }
    if (1 <= kase && kase <= 2) return C12::solve();
    if (m == 1) return C3::solve();
    if (m == 2) return C46::solve();
}
bool Med;
signed main() {
    cin.tie(0), cout.tie(0)->sync_with_stdio(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    clock_t cl = clock();
    for (int i = 1; i <= T; i++) work(c, i);
    cerr << (clock()-cl)*1.0/CLOCKS_PER_SEC << "s\n";
    cerr << (&Med-&Mbeg)*1.0/1024/1024 << " MB\n";
    return 0;
}
