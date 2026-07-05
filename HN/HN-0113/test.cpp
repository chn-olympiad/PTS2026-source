#include<bits/stdc++.h>

using namespace std;

const int MAXN = 1e5 + 15, MOD = 998244353;

int qpow(int a, int b) {
    int ans = 1;
    for(; b; b >>= 1) {
        if(b & 1) ans = 1LL * ans * a % MOD;
        a = 1LL * a * a % MOD;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int a, b;
    cin >> a >> b;
    cout << qpow(a, b);
    return 0;
}