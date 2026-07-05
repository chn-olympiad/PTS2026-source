#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 1 << 30;

signed main() {
    srand(time(nullptr));

    int c = 3, T = 30;
    cout << c << ' ' << T << '\n';

    while (T--) {
        int n = rand() % 250 + 1, m = 1;
        cout << n << ' ' << m << '\n';
        int sum = 0;
        for (int i = 1; i <= n; ++i) {
            int now = rand() % mod;
            sum ^= now;
            cout << now << " \n"[i == n];
        }
        if (rand() & 1) cout << sum << '\n';
        else cout << rand() % mod << '\n';
    }
}