#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 255;
int n, m, a[MAXN * 3], b[MAXN], c, t, tmp[MAXN];
int l, r, chos[MAXN], tot = 0;
bool found = false;

void dfs() {
    if (r - l + 1 == m) {
        bool flag = true;
        for (int i = 1; i <= m; ++i) {
            if (b[i] ^ a[l + i - 1]) {
                flag = false;
                break;
            }
        }

        if (flag) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; ++i) cout << chos[i] << ' ';
            cout << '\n';
            found = true;
            return;
        }

        return;
    }

    chos[++tot] = 1;
    int x = a[l], y = a[l + 1];
    l += 2, ++r, a[r] = x ^ y;
    dfs();
    l -= 2, --r, a[l] = x, a[l + 1] = y, --tot;
    if (found) return;

    chos[++tot] = 2;
    x = a[r], y = a[r - 1];
    r -= 2, --l, a[l] = x ^ y;
    dfs();
    ++l, r += 2, a[r] = x, a[r - 1] = y, --tot;
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> c >> t;
    if (c <= 2) {
        while (t--) {
            int suma = 0, sumb = 0;
            cin >> n >> m;
            for (int i = n + 1; i <= n * 2; ++i) cin >> a[i], suma ^= a[i];
            for (int i = 1; i <= m; ++i) cin >> b[i], sumb ^= b[i];

            found = false, tot = 0;
            if (suma == sumb) {
                l = n + 1, r = n * 2;
                dfs();
            }

            if (!found) {
                cout << "No\n";
            }
        }
    } else if (c == 3) {
        while (t--) {
            int suma = 0, sumb = 0;
            cin >> n >> m;
            for (int i = 1; i <= n; ++i) cin >> a[i], suma ^= a[i];
            for (int i = 1; i <= m; ++i) cin >> b[i], sumb ^= b[i];

            if (suma == sumb) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; ++i) cout << 1 << ' ';
                cout << '\n';
            } else {
                cout << "No\n";
            }
        }
    } else {
        while (t--) {
            int suma = 0, sumb = 0;
            cin >> n >> m;
            for (int i = 1; i <= n; ++i) cin >> a[i], suma ^= a[i];
            for (int i = 1; i <= m; ++i) cin >> b[i], sumb ^= b[i];

            int x = suma;
            if (suma == sumb) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; ++i) {
                    cout << i % 2 + 1 << ' ';
                }
                cout << '\n';
            } else {
                cout << "No\n";
            }
        }
    }
}