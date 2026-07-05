#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n, m, a[100002], b[100002], c, T;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out","w",stdout);
    cin >> c >> T;
    while (T -- ) {
        cin >> n >> m;
        for (ll i = 1; i <= n; i ++ ) cin >> a[i];
        for (ll i = 1; i <= m; i ++ ) cin >> b[i];
        if (m == 1) {
            for (ll i = 2; i <= n; i ++ ) a[i] ^= a[i - 1];
            if (a[n] == b[1]) {
                cout << "Yes\n";
                for (ll i = 1; i < n; i ++ ) cout << "1 ";
                cout << "\n";
            }
            else cout << "No\n";
        }
    }
}