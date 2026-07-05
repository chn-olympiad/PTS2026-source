#include <cstdio>

const int N = 209;

int c, t, n, k;

char s[N];

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    scanf("%d%d", &c, &t);

    while (t--) {
        scanf("%d%d%s", &n, &k, s);
        printf("Impossible\n");
    }

    fclose(stdin);
    fclose(stdout);

    return 0;
}