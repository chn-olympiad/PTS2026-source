#include <bits/stdc++.h>
using namespace std;

int a[255], b[255], c[255];
int cc, T, n, m, fl;

void dfs(int x, int l, int r) {
    if (fl) return;
    if (x > n - m) {
        int eq = 1;
        for (int i = l; i <= r; i++)
            if (a[i] != b[i - l + 1]) eq = 0;
        if (eq == 1) {
            fl = 1;
            cout << "Yes\n";
            for (int i = 1; i < x; i++)
                cout << c[i] << ' ';
            cout << '\n';
        }
        return;
    }
    c[x] = 1;
    int t1 = a[l], t2 = a[l + 1], t3 = a[r + 1];
    a[r + 1] = t1 ^ t2;
    dfs(x + 1, l + 2, r + 1);
    if (fl) return;
    a[l] = t1, a[l + 1] = t2, a[r + 1] = t3;
    c[x] = 2;
    t1 = a[r], t2 = a[r - 1], t3 = a[l - 1];
    a[l - 1] = t1 ^ t2;
    dfs(x + 1, l - 1, r - 2);
    if (fl) return;
    a[r] = t1, a[r - 1] = t2, a[l - 1] = t3;
}

void solve() {
    cin >> n >> m;
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        sum ^= a[i];
    }
    for (int i = 1; i <= m; i++)
        cin >> b[i];
    if (m == 1) {
        if (sum == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++)
                cout << "1 ";
            cout << '\n';
        }
        else cout << "No\n";
        return;
    }
    if (cc <= 2) {
        fl = 0;
        dfs(1, 1, n);
        if (!fl) cout << "No\n";
        return;
    }
    if (m <= 2) {
        if ((b[1] ^ b[2]) != sum) {
            cout << "No\n";
            return;
        }
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++)
            cout << "1 ";
        cout << '\n';
        return;
    }
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> cc >> T;
    while (T--) solve();
    return 0;
}