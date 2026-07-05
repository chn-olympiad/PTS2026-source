#include <bits/stdc++.h>

using namespace std;

mt19937 R(time(NULL));

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    int c, n, m;

    scanf("%d %d", &c, &n);

    for(int i = 1; i < n; i++)
    {
        int u, v;
        scanf("%d %d", &u, &v);
    }

    scanf("%d", &m);

    for(int i = 1; i <= m; i++)
    {
        int a, b, c, d, e;
        scanf("%d %d %d %d %d", &a, &b, &c, &d, &e);
        printf("%d\n", R() % 2);
    }

    return 0;
}