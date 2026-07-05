#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int n, m;
int a[N], b[N];
list<int> A;
vector<int> res;
bool dfs(int u)
{
    if (!u)
    {
        int c = 0;
        for (auto i : A)
        {
            if (i != b[++ c])return 0;
        }
        return 1;
    }
    int x = A.front(); A.pop_front();
    int y = A.front(); A.pop_front();
    A.push_back(x ^ y);
    res.push_back(1);
    if(dfs(u - 1))return 1;
    res.pop_back();
    A.pop_back(); A.push_front(y); A.push_front(x);
    // -----
    x = A.back(), A.pop_back();
    y = A.back(), A.pop_back();
    A.push_front(x ^ y);
    res.push_back(2);
    if (dfs(u - 1))return 1;
    res.pop_back();
    A.pop_front(); A.push_back(y); A.push_back(x);
    return 0;
}
void sub3()
{
    int a = 0, b = 0;
    for (int i = 1, x; i <= n; i ++)
    {
        scanf("%d", &x);
        a ^= x;
    }
    scanf("%d", &b);
    if (a == b)
    {
        puts("Yes");
        for (int i = 0; i < n - m; i ++)printf("1 ");
    }
    else puts("No");
}
void sub12()
{
    res.clear();
    A.clear();
    for (int i = 1, x; i <= n; i ++)
    {
        scanf("%d", &x);
        A.push_back(x);
    }
    for (int i = 1; i <= m; i ++)scanf("%d", &b[i]);
    bool flag = dfs(n - m);
    puts(flag ? "Yes" : "No");
    if (flag)
    {
        for (int i : res)printf("%d ", i);
        puts("");
    }
}
void work()
{
    scanf("%d%d", &n, &m);
    if (m == 1)
    {
        sub3();
        return;
    }
    if (n <= 16 && m <= 16)
    {
        sub12();
        return;
    }
    for (int i = 1; i <= n; i ++)scanf("%d", &a[i]);
    for (int i = 1; i <= m; i ++)scanf("%d", &b[i]);
    puts("No");
}
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T;
    scanf("%d%d", &c, &T);
    while (T --)work();
    return 0;
}
