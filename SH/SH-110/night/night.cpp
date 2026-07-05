#include <bits/stdc++.h>
using namespace std;

const int N = 260;

int c, T;
int n, m;
int A[N], B[N];

void solve_0()
{
    deque<int> a;
    int k = n - m;
    for (int sta = 0; sta < (1 << k); sta ++ )
    {
        while (a.size()) a.pop_back();
        for (int i = 1; i <= n; i ++ ) a.push_back(A[i]);
        for (int i = 0; i < k; i ++ )
            if (sta >> i & 1)
            {
                int x = a.back(); a.pop_back();
                int y = a.back(); a.pop_back();
                a.push_front(x ^ y);
            }
            else
            {
                int x = a.front(); a.pop_front();
                int y = a.front(); a.pop_front();
                a.push_back(x ^ y);
            }
        bool flag = true;
        for (int i = 1; i <= m; i ++ )
        {
            int x = a.front(); a.pop_front();
            if (x != B[i]) {flag = false; break; }
        }
        if (flag)
        {
            puts("Yes");
            for (int i = 0; i < k; i ++ )
                if (sta >> i & 1) printf("2 ");
                else printf("1 ");
            puts("");
            return ;
        }
    }

    puts("No");
}

void solve_1()
{
    int sum = 0;
    for (int i = 1; i <= n; i ++ ) sum ^= A[i];
    if (sum != B[1]) puts("No");
    else
    {
        puts("Yes");
        for (int i = 1; i < n; i ++ ) printf("1 ");
        puts("");
    }
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    scanf("%d%d", &c, &T);
    while (T -- )
    {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i ++ ) scanf("%d", &A[i]);
        for (int i = 1; i <= m; i ++ ) scanf("%d", &B[i]);
        if (c <= 2) solve_0();
        else if (c == 3) solve_1();
        else puts("No");
    }
    return 0;
}
