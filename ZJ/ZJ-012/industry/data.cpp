#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("industry.in", "w", stdout);
    srand(random_device{}());
    int c = 0, n = rand() % 1000 + 2;
    printf("%d\n%d\n", c, n);
    int o = rand() % 3;
    if(o == 0) {
        int x = rand() % n + 1;
        for(int i = 1; i <= n; i++) if(i ^ x) {
            printf("%d %d\n", i, x);
        }
    }
    else {
        for(int i = 1; i < n; i++) {
            printf("%d %d\n", rand() % i + 1, i + 1);
        }
    }
    int m = 100000;
    printf("%d\n", m);
    while(m--) {
        int s = rand() % n + 1, t = rand() % n + 1, ox = 0, oy = 0, r = o == 0 ? (rand() % n + 1) : o;
        printf("%d %d %d %d %d\n", s, t, ox, oy, r);
    }
    return 0;
}