#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("night.in", "w", stdout);
    int T = 1000, c = 0;
    srand(random_device{}());
    printf("%d %d\n", c, T);
    while(T--) {
        int n = rand() % 15 + 2, m = 2;
        printf("%d %d\n", n, m);
        for(int i = 1; i <= n; i++) printf("%d ", rand() % 16);puts("");
        for(int i = 1; i <= m; i++) printf("%d ", rand() % 16);puts("");
    }
    return 0;
}