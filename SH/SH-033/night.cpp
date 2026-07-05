#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int n, m, a[N], b[N], A, B;
void solve() {
    cin >> n >> m, A = B = 0;
    for (int i = 1; i <= n; i++) cin >> a[i], A ^= a[i];
    for (int i = 1; i <= m; i++) cin >> b[i], B ^= b[i];
    if (A != B) {cout << "No\n"; return;}
    if (m == 1) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
        cout << '\n';
        return;
    }
    if (n <= 16) {
        int q[50], l, r;
        for (int i = 0; i < (1 << (n - m)); i++) {
            l = n + 1, r = 2 * n;
            for (int i = l; i <= r; i++) q[i] = a[i - n];
            for (int j = 0; j < n - m; j++) {
                if ((i >> j) & 1) r -= 2, q[--l] = q[r + 1] ^ q[r + 2];
                else l += 2, q[++r] = q[l - 1] ^ q[l - 2];
            }
            int flag = 1;
            for (int j = l; j <= r; j++) if (q[j] != b[j - l + 1]) flag = 0;
            if (flag) {
                cout << "Yes\n";
                for (int j = 0; j < n - m; j++) cout << ((i >> j) & 1) + 1 << ' ';
                cout << '\n';
                return;
            }
        }
        cout << "No\n";
        return;
    }
}
int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T; cin >> c >> T;
    while (T--) solve();
}