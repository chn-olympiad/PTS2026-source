#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;

int qow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = 1ll * res * a % mod;
        b >>= 1, a = 1ll * a * a % mod;
    }
    return res;
}
int main() {
    int T, n, m;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        cout << 1ll * n * qow(m, mod - 2) % mod << '\n';
    }
    return 0;
}