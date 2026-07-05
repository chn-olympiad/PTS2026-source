#include <bits/stdc++.h>

using namespace std;

int n, m, OK;
int a[310], b[310], k[310];

bool check()
{
    deque<int> Q;

    for(int i = 1; i <= n; i++)
    {
        Q.push_back(a[i]);
    }
    for(int i = 1; i <= n - m; i++)
    {
        if(k[i] == 1)
        {
            int x = Q.front();
            Q.pop_front();
            int y = Q.front();
            Q.pop_front();
            Q.push_back(x ^ y);
        }
        else if(k[i] == 2)
        {
            int x = Q.back();
            Q.pop_back();
            int y = Q.back();
            Q.pop_back();
            Q.push_front(x ^ y);
        }
    }

    for(int i = 1; i <= m; i++)
    {
        if(Q.front() != b[i])
        {
            return false;
        }
        Q.pop_front();
    }

    return true;
}

void dfs(int step)
{
    if(OK == true)
    {
        return;
    }
    if(step == n - m + 1)
    {
        if(check())
        {
            OK = true;

            printf("Yes\n");
            for(int i = 1; i <= n - m; i++)
            {
                printf("%d ", k[i]);
            }
            printf("\n");
        }
        return;
    }

    k[step] = 1;
    dfs(step + 1);
    k[step] = 2;
    dfs(step + 1);
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int c, T;
    scanf("%d %d", &c, &T);

    while(T--)
    {
        scanf("%d %d", &n, &m);

        int sumA = 0, sumB = 0;
        OK = false;

        for(int i = 1; i <= n; i++)
        {
            scanf("%d", &a[i]);
            sumA ^= a[i];
        }

        for(int i = 1; i <= m; i++)
        {
            scanf("%d", &b[i]);
            sumB ^= b[i];
        }

        if(sumA != sumB)
        {
            printf("No\n");
            continue;
        }

        if(n - m >= 20)
        {
            if(sumA == sumB)
            {
                printf("Yes\n");
                for(int i = 1; i <= n - m; i++)
                {
                    printf("%d ", 1);
                }
                printf("\n");
            }
            else
            {
                printf("No\n");
            }
        }
        else
        {
            dfs(1);

            if(!OK)
            {
                printf("No\n");
            }
        }
    }

    return 0;
}