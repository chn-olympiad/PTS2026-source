#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int ID, t, n, m, a[N], b[N];
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
    cin >> ID >> t;
    while (t--) {
        cin >> n >> m;
        int c = 0;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            c ^= a[i];
        }
        int d = 0;
        for (int i = 1; i <= m; i++) {
            cin >> b[i];
            d ^= b[i];
        }
        if (c != d) cout << "No" << endl;
        else {
            cout << "Yes" << endl;
            for (int i = 1; i <= n - m; i++)  cout << 1 << ' ';
            cout << endl;
        }
    }
    return 0;
}
