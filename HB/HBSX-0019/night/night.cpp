// n <= 16 and m <= 1 - 12pts.

#include <bits/stdc++.h>
#define pr(x) (x - 1)
#define nd(x) (x + 1)
using namespace std;

constexpr int N = 255;

int c, t, n, m, a[N], b[N], tmp[N];

int main() {
    FILE *FIN = freopen("night.in", "r", stdin), *FOUT = freopen("night.out", "w", stdout);

    cin.tie(0) -> sync_with_stdio(false);

    cin >> c >> t;

    while (t--) {
        cin >> n >> m;
        for (int i = 1; i <= n; ++i) cin >> a[i];
        for (int i = 1; i <= m; ++i) cin >> b[i];

        if (n <= 20) {
            if (n == m) {
                bool fl = true;
                for (int i = 1; i <= n; ++i) if (a[i] != b[i]) fl = false;
                if (fl) cout << "Yes" << '\n' << '\n';
                else cout << "No" << '\n';

                continue;
            }
            
            int d = n - m;
            bool flag = false;

            for (int s = 0; s < (1 << d); ++s) {
                int l = n + 1, r = n * 2;
                for (int i = l, j = 1; i <= r; ++i, ++j) tmp[i] = a[j];

                for (int bit = 0; bit < d; ++bit) {
                    if (s >> bit & 1) tmp[--l] = tmp[r] ^ tmp[pr(r)], r -= 2;
                    else tmp[++r] = tmp[l] ^ tmp[nd(l)], l += 2;
                }

                bool fl = true;
                for (int i = 1, j = l; i <= m; ++i, ++j) if (b[i] != tmp[j]) fl = false;

                if (fl) {
                    cout << "Yes" << '\n';
                    for (int bit = 0; bit < d; ++bit) {
                        if (s >> bit & 1) cout << 2 << ' ';
                        else cout << 1 << ' ';
                    }
                    cout << '\n';
                    flag = true;

                    break;
                }
            }

            if (!flag) cout << "No" << '\n';

            continue;
        }

        // m = 1.

        int s = 0;
        for (int i = 1; i <= n; ++i) s ^= a[i];

        if (s == b[1]) {
            cout << "Yes" << '\n';
            for (int i = 1; i < n; ++i) cout << 1 << ' ';
            cout << '\n';
        }
        else cout << "No" << '\n';
    }

    return 0;
}