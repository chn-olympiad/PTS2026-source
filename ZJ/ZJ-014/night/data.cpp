#include <bits/stdc++.h>
using namespace std;
const long long mod = 1ll << 30;
int main() {
    mt19937_64 rnd(time(0));
    int ic = 0, T = 30;
    printf("%d %d\n", ic, T);
    while (T--) {
        int n = 250, m = 2;
        printf("%d %d\n", n, m);
        for (int i = 1; i <= n; ++i) printf("%llu ", rnd() % mod); puts("");
        for (int i = 1; i <= m; ++i) printf("%llu ", rnd() % mod); puts("");
    }
    return 0;
}