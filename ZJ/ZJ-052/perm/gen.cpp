#include <bits/stdc++.h>
const int n = 30000;
int a[n];

void gen() {
    printf("%d\n", n);
    std::random_device rd;
    std::mt19937 mt(rd());
    for (int i = 0; i < n; ++i) a[i] = i;
    std::shuffle(a, a + n, mt);
    for (int i = 0; i < n; ++i) {
        printf("%d", a[i]);
        if (i == n - 1) putchar('\n');
        else putchar(' ');
    }
}

int main() {
    freopen("perm4.in", "w", stdout);
    int t = 10;
    printf("0 10\n");
    while (t--) {
        gen();
    }
    return 0;
}

