#include <bits/stdc++.h>
using namespace std;

const int N = 260;

int n, m;
int a[N], b[N];
int t[N];
bool flag = false;

bool check()
{
    deque<int> q;
    for (int i = 1; i <= n; i ++ ) q.push_back(a[i]);
    for (int i = 1; i <= n - m; i ++ )
    {
        if (t[i] == 1)
        {
            int x = q.front(); q.pop_front();
            int y = q.front(); q.pop_front();
            q.push_back(x ^ y);
        }
        else
        {
            int x = q.back(); q.pop_back();
            int y = q.back(); q.pop_back();
            q.push_front(x ^ y);
        }
    }
    for (int i = 1; i <= m; i ++ )
    {
        int x = q.front(); q.pop_front();
        if (x != b[i]) return false;
    }
    return true;
}

void dfs(int x, int n)
{
    if (flag) return;
    if (x > n)
    {
        if (check())
        {
            printf("Yes\n");
            for (int i = 1; i <= n; i ++ ) printf("%d ", t[i]);
            putchar('\n');
            flag = true;
        }
        return;
    }
    t[x] = 1; dfs(x + 1, n);
    if (flag) return;
    t[x] = 2; dfs(x + 1, n);
    if (flag) return;
}

void solve(int c)
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++ ) scanf("%d", &a[i]);
    for (int i = 1; i <= m; i ++ ) scanf("%d", &b[i]);
    if (m == 1)
    {
        int sum = 0;
        for (int i = 1; i <= n; i ++ ) sum ^= a[i];
        printf(sum == b[1] ? "Yes\n" : "No\n");
        if (sum == b[1])
        {
            for (int i = 1; i < n; i ++ ) printf("1 ");
        }
        putchar('\n');
        return;
    }
    flag = false; dfs(1, n - m);
    if (!flag) printf("No\n");
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T; scanf("%d%d", &c, &T);
    while (T -- ) solve(c);
    return 0;
}