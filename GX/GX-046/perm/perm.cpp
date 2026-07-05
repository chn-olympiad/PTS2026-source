#include <bits/stdc++.h>
#include "perm.h"
const int N = 3e4 + 5;

int z, a[N], cnt;
bool vis[N], flag[N];

struct ss
{
    int i, val;
}b[N];
bool cmp(ss s1, ss s2)
{
    return s1.val > s2.val;
}

void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    std::vector<int> f(n, 0);
    z = cnt = 0;
    memset(vis, 0, sizeof(vis));
    memset(flag, 0, sizeof(flag));
    memset(a, 0, sizeof(a));
    for(int x = n - 1; x > 0; x--)
    {
        a[x] = query(0, x - 1);
        if(a[x] == 0)
        {
            z = x;
            break;
        }
        if(x == n - 1 || a[x] < a[x + 1])
        {
            b[++cnt].i = x;
            b[cnt].val = a[x];
            f[x] = a[x], vis[a[x]] = 1, flag[x] = 1;
        }
    }
    f[z] = 0, vis[0] = flag[z] = 1;
    for(int x = 0; x < z; x++)
    {
        a[x] = query(x + 1, n - 1);
        if(x == 0 || a[x] < a[x - 1])
        {
            b[++cnt].i = x;
            b[cnt].val = a[x];
            f[x] = a[x], vis[a[x]] = 1, flag[x] = 1;
        }
    }
    std::sort(b + 1, b + 1 + cnt, cmp);
    // printf("f: ");for(int x = 0; x < f.size(); x++) printf("%d ", f[x]);printf("\n");
    // printf("vis: ");for(int x = 0; x < n; x++) printf("%d ", vis[x]);printf("\n");
    // printf("flag: ");for(int x = 0; x < n; x++) printf("%d ", flag[x]);printf("\n");
    // printf("a: ");for(int x = 0; x < n; x++) printf("%d ", a[x]);printf("\n");
    // printf("b: ");for(int x = 1; x <= cnt; x++) printf("(i:%d, val:%d) ", b[x].i, b[x].val);printf("\n");
    int i = n - 1;
    for(int x = 1; x <= cnt; x++)
    {
        ss cur = b[x];
        // printf("x = %d (%d, %d)\n", x, cur.i, cur.val);
        if(cur.i < z)
        {
            for(int y = cur.i + 1; y < n; y++)
            {
                if(flag[y]) break;
                // printf("y = %d i = %d  ", y, i);
                while(vis[i]) --i;
                // printf("%d\n", i);
                f[y] = i--;
            }
        }
        else
        {
            for(int y = cur.i - 1; y >= 0; y--)
            {
                if(flag[y]) break;
                while(vis[i]) --i;
                f[y] = i--;
            }
        }
    }
    // printf("f: ");
    // for(int x = 0; x < f.size(); x++) printf("%d ", f[x]);
    // printf("\n");
    return f;
}
