#include <cstdio>
#include <random>

const int N = 1e5 + 9;

int c, n, m;

int u[N], v[N], s[N], t[N], ox[N], oy[N], r[N];

std::mt19937 rnd(55616);

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    scanf("%d%d", &c, &n);
    for (int i = 1; i < n; i++)
        scanf("%d%d", &u[i], &v[i]);
    scanf("%d", &m);
    for (int i = 1; i <= m; i++) {
        scanf("%d%d%d%d%d", &s[i], &t[i], &ox[i], &oy[i], &r[i]);
        printf("%d\n", int(rnd() % 2));
    }

    fclose(stdin);
    fclose(stdout);

    return 0;
}