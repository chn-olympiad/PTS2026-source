
#include<bits/stdc++.h>
using namespace std;
#define I inline
const int p = 998244353;
I int Pow(int a, int b) {
    int ans = 1;
    while(b) {
        if(b & 1) ans = 1ll * ans * a % p;
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return ans;
}
int main() {
    cout << 1ll * Pow(4, p - 2) % p << '\n';
    for(int i = 1; i <= 1000; i++) {
        for(int j = 1; j <= 1000; j++) if(i != j) {
            if(1ll * i * Pow(j, p - 2) % p == 549034400) {
                cout << i << ' ' << j << '\n';
                return 0;
            }
        }
    }
    return 0;
}