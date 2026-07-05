#include <bits/stdc++.h>

#define debug(x) (cout << #x << " " << x << "\n")

using namespace std;

using ll = long long;

ll c, T, n, k;

string s;

bool check(ll x, ll len) {
    string t = "#";
    ll cnt = 0, sum = 0;
    while (x) {
        t += char((x & 1) + '0');
        x >>= 1, ++ cnt;
    }
    while (cnt < len) {
        t += "0";
        ++ cnt;
    }
    bool f1 = 0, f2 = 0;
    for (ll i = 1; i + n - 1 <= cnt; i++) if ("#" + t.substr(i, n) == s) {
        f1 = 1;
        break;
    }
    for (ll i = 1; i <= cnt; i++) {
        for (ll j = 1; j + i - 1 <= cnt; j++) if ("#" + t.substr(j, i) < s) {
            ++ sum;
        }
    }
    f2 = (sum == k);
    return f1 && f2;
}

void printout(ll x, ll len) {
    ll cnt = 0;
    while (x) {
        cout << (x & 1);
        x >>= 1, ++ cnt;
    }
    while (cnt < len) cout << "0", ++ cnt;
    cout << "\n";
}

void solveA() {
    while (T --) {
        cin >> n >> k >> s;
        s = '#' + s;
        bool f = 1;
        for (ll i = n; i <= 15; i++) {
            for (ll j = 0; j < (1 << i); j++) {
                if (check(j, i)) {
                    printout(j, i);
                    f = 0;
                    break;
                }
            }
            if (!f) break;
        }
        if (f) cout << "Impossible\n";
    }
}

void solveB() {
    while (T --) {
        cin >> n >> k >> s;
        ll l = n - 1, r = k + (n - 1) * (n - 2) / 2;
        if (r % l || r / l < n) {
            cout << "Impossible\n";
            continue;
        }
        for (ll i = 1; i <= r / l; i++) cout << "0";
        cout << "\n";
    }
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> T;
    if (1 <= c && c <= 3) solveA();
    if (4 <= c && c <= 6) solveB();
    return 0;
}