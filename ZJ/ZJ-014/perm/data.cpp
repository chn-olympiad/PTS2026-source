#include <bits/stdc++.h>
using namespace std;
int ans[1230123];
int main() {
    mt19937 rnd(time(0));
    int T = 20, n = 100;
    printf("0 %d\n", T);
    for (int i = 1; i <= n; ++i) ans[i] = n - i;
    while (T--) {
        printf("%d\n", n);
        for (int i = 1; i <= 3; ++i) swap(ans[rnd() % n + 1], ans[rnd() % n + 1]);
        for (int i = 1; i <= n; ++i) printf("%d ", ans[i]); puts("");
        for (int i = 1; i <= n; ++i) ans[i] = n - i;
    }
    return 0;
}