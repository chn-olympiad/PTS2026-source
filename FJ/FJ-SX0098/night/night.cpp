#include <bits/stdc++.h>

using namespace std;

const int N = 300;

int n, m, a[N], b[N], vis[N], asl, as[N];

void check()
{
    deque<int> dq;
    for (int i = 1; i <= n; i++) dq.push_back(a[i]);
    for (int i = 1; i <= n - m; i++)
    {
        if (vis[i] == 2)
        {
            int x = dq.back(); dq.pop_back();
            int y = dq.back(); dq.pop_back();
            dq.push_front((x ^ y));
        }
        else 
        {
            int x = dq.front(); dq.pop_front();
            int y = dq.front(); dq.pop_front();
            dq.push_back((x ^ y));
        }
    }

    int cnt = 1;
    while (!dq.empty())
    {
        if (b[cnt] != dq.front()) break;
        dq.pop_front();
        cnt++;
    }
    if (dq.empty())
    {
        asl = 1;
        for (int i = 1; i <= n - m; i++)
        {
            as[i] = vis[i];
        }
    }
    return ;
}

void dfs(int now)
{
    if (now == n - m + 1)
    {
        check();
        return ;
    }
    vis[now] = 1;
    dfs(now + 1);
    vis[now] = 2;
    dfs(now + 1);
}

void print()
{
    if (asl == 1)
    {
        printf("Yes\n");
        for (int i = 1 ;i <= n - m; i++)
        {
            printf("%d ", as[i]);
        }
        printf("\n");
    }
    else 
    {
        printf("No\n");
    }
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T;
    scanf("%d%d", &c, &T);
    while (T--)
    {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for (int j = 1; j <= m; j++) scanf("%d", &b[j]);
        asl = 0;
        dfs(1);
        print();
    }
    return 0;
}