#include <bits/stdc++.h>

#define debug(x) (cout << #x << " " << x << "\n")

using namespace std;

using ll = long long;

const int N = 300;

ll c, T, n, m, a[N], b[N];

bool check(ll x) {
    deque<ll> dq;
    string ans = "";
    for (ll i = 1; i <= n; i++) dq.push_back(a[i]);
    for (ll i = 1; i <= n - m; i++) {
        if (x & 1) {
            ll tmp1 = dq.back(); dq.pop_back();
            ll tmp2 = dq.back(); dq.pop_back();
            dq.push_front(tmp1 ^ tmp2);
            ans += "2 ";
        } else {
            ll tmp1 = dq.front(); dq.pop_front();
            ll tmp2 = dq.front(); dq.pop_front();
            dq.push_back(tmp1 ^ tmp2);
            ans += "1 ";
        }
        x >>= 1;
    }
    for (ll i = 1; i <= m; i++) if (dq[i - 1] != b[i]) return 0;
    cout << "Yes\n" << ans << "\n";
    return 1;
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> T;
    while (T --) {
        cin >> n >> m;
        for (ll i = 1; i <= n; i++) cin >> a[i];
        for (ll i = 1; i <= m; i++) cin >> b[i];
        if (1 <= c && c <= 2) {
            bool f = 1;
            for (ll i = 0; i < (1 << n - m); i++) {
                if (check(i)) {
                    f = 0;
                    break;
                }
            }
            if (f) cout << "No\n";
            continue;
        }
        if (c == 3) {
            for (ll i = 2; i <= n; i++) a[1] ^= a[i];
            if (a[1] != b[1]) {
                cout << "No\n";
            } else {
                cout << "Yes\n";
                for (ll i = 1; i <= n - m; i++) cout << "1 ";
                cout << "\n";
            }
            continue;
        }
        // if (7 <= c && c <= 11) {
        //     if ((n - m) % 3) {
        //         cout << "No\n";
        //         continue;
        //     }
        //     if (n == m) {
        //         cout << "Yes\n\n";
        //         continue;
        //     }
        //     bool f = 1;
        //     for (ll i = m + 1; i <= n; i++) a[m] ^= a[i];
        //     for (ll i = 1; i <= m; i++) if (a[i] != b[i]) {
        //         cout << "No\n";
        //         f = 0;
        //         break;
        //     }
        //     if (f) {
        //         cout << "Yes\n";
        //         //let a[m]^a[m+1]^...^a[n].
        //         //the first step is to union 4 values a[n],a[n-1],a[n-2],a[n-3].
        //         //then do "2 2 1" for ((n-m+1)-4)/3 times.It's actually (n-m-3)/3 times.
        //         //So finally, do "2 2 1" for (n-m-3)/3+1 times.
        //         for (ll i = 0; i <= (n - m - 3) / 3; i++) cout << "2 2 1";
        //         cout << "\n";
        //     }
        //     continue;
        // }
        cout << "No\n";
    }
    return 0;
}