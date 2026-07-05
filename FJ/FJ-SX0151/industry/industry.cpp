#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 10, M = N * 2;

int h[N], e[M], ne[M], idx, d[N];
int mid, p[N], ag1[N], ag2[N];
int dep[N], fa[N][30];

void add(int a, int b) {e[idx] = b, ne[idx] = h[a], h[a] = idx ++ , d[a] ++ ;}

bool check(int x, int y, int r)
{
    if (x == mid)
    {
        if (y == mid) return r >= 1;
        else return r >= 2;
    }
    else
    {
        if (y == x) return r >= 1;
        else if (y == mid) return r >= 2;
        else return r >= 3;
    }
}

void dfs(int u, int fat)
{
    dep[u] = dep[fat] + 1, fa[u][0] = fat;
    for (int k = 1; k <= 20; k ++ ) fa[u][k] = fa[fa[u][k - 1]][k - 1];
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == fat) continue;
        dfs(j, u);
    }
}

int LCA(int a, int b)
{
    if (dep[a] < dep[b]) swap(a, b);
    for (int k = 20; ~k; k -- )
    {
        if (dep[fa[a][k]] >= dep[b]) a = fa[a][k];
    }
    if (a == b) return a;
    for (int k = 20; ~k; k -- )
    {
        if (fa[a][k] != fa[b][k]) a = fa[a][k], b = fa[b][k];
    }
    return fa[a][0];
}

int get_dist(int a, int b)
{
    int lca = LCA(a, b);
    return dep[a] + dep[b] - dep[lca] * 2;
}

void solve(int c)
{
    int n, m; scanf("%d", &n);
    for (int i = 1; i <= n; i ++ ) h[i] = -1, d[i] = 0; idx = 0;
    for (int i = 1, a, b; i < n; i ++ )
    {
        scanf("%d%d", &a, &b);
        add(a, b), add(b, a);
    }
    scanf("%d", &m);
    if (c == 1)
    {
        for (int i = 1; i <= n; i ++ )
        {
            if (d[i] == n - 1) {mid = i; break;}
        }
        while (m -- )
        {
            int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            int tot = 0, tot1 = 0, tot2 = 0;
            if (s == t) p[ ++ tot] = s;
            else
            {
                if (s == mid || t == mid) p[ ++ tot] = s, p[ ++ tot] = t;
                else p[ ++ tot] = s, p[ ++ tot] = mid, p[ ++ tot] = t;
            }
            if (!ox) ag1[ ++ tot1] = s;
            else
            {
                tot1 = tot;
                for (int i = 1; i <= tot; i ++ ) ag1[i] = p[i];
            }
            if (!oy) ag2[ ++ tot2] = t;
            else
            {
                tot2 = tot;
                for (int i = 1; i <= tot; i ++ ) ag2[i] = p[i];
            }
            int res = 0;
            for (int i = 1; i <= tot1; i ++ )
                for (int j = 1; j <= tot2; j ++ )
                {
                    if (check(ag1[i], ag2[j], r)) res ++ ;
                }
            printf("%d\n", res);
        }
        return;
    }
    if (c == 2)
    {
        dfs(1, 0);
        while (m -- )
        {
            int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (!ox && !oy)
            {
                if (s == t) printf("1\n");
                else printf("0\n");
            }
            else if (!ox && oy) printf("1\n");
            else if (ox && !oy) printf("1\n");
            else printf("%d\n", get_dist(s, t) + 1);
        }
        return;
    }
}

int main()
{
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c, T = 1; scanf("%d", &c);
    while (T -- ) solve(c);
    return 0;
}