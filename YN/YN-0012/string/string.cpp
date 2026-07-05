#include <bits/stdc++.h>

using namespace std;
using ll = long long;

namespace sol {

ll calc(ll n, ll len) {
    ll x = 0;
    for (ll i = 0; i < min(n - 1, len); ++i) {
        x += len - i;
    }
    return x;
}

void solve1() {
    ll n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    if (k < calc(n, n)) {
        cout << "Impossible\n";
        return;
    }
//    for (ll len = n; ; ++len) {
//        ll x = calc(n, len);
//        if (x == k) {
//            cout << string(len, '0') << '\n';
//            break;
//        } else if (x > k) {
//            cout << "Impossible\n";
//            break;
//        }
//    }
    string ss;
    for (; k; ) {
        ll l = 1, r = 10000, ans = -1;
        while (l <= r) {
            ll mid = l + (r - l) / 2;
            if (calc(n, mid) <= k) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        k -= calc(n, ans);
        if (!ss.empty()) {
            ss.push_back('1');
        }
        ss += string(ans, '0');
    }
    cout << ss << '\n';
}

void solve2() {
    ll n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    for (ll ln = 1; ln <= 15; ++ln) {
        for (ll i = 0; i < (1ll << ln); ++i) {
            string ss;
            for (ll j = 0; j < ln; ++j) {
                ss.push_back(((i >> j) & 1) + '0');
            }
            if (ss.find(s) == string::npos) {
                continue;
            }
            ll cnt = 0;
            for (ll len = 1; len <= ln; ++len) {
                for (ll l = 0, r = len - 1; r < ln; ++l, ++r) {
                    cnt += (ss.substr(l, len) < s);
                }
            }
            if (cnt == k) {
                cout << ss << '\n';
                return;
            }
        }
    }
    cout << "Impossible\n";
}

void run() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ll c, t;
    cin >> c >> t;
    while (t--) {
        if (4 <= c && c <= 6) {
            solve1();
        } else {
            solve2();
        }
    }
}
}

int main() {
    sol::run();
}
