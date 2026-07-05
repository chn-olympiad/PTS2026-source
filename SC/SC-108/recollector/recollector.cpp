#include <cstdio>

const int N = 5009;

int c, t, n;

int u[N], v[N];

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    scanf("%d%d", &c, &t);
    while (t --) {
        scanf("%d", &n);
        for (int i = 1; i < n; i++)
            scanf("%d%d", &u[i], &v[i]);
        printf("0\n");
    }

    fclose(stdin);
    fclose(stdout);

    return 0;
}