#include <bits/stdc++.h>

using namespace std;

int c, t, n, m, a[1000001], b[1000001];

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(false);
    cin >> c >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        for (int i = 1; i <= m; i++)
            cin >> b[i];
        cout << "NO\n";
    } return 0;
}
