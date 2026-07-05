#include <bits/stdc++.h>
using namespace std;
#define int long long

int c, T, n, m, flag, a[260], b[260], q[260], l, r, xuan[260];

void insert()
{
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= m; i++)
        cin >> b[i];
}

void dfs(int x)
{
    if(x > n - m)
    {
        for(int i = 1; i <= m; i++)
            if(q[i + l - 1] != b[i])
                return ;
        cout << "Yes\n";
        for(int i = 1; i <= n - m; i++)
            cout << xuan[i] << " ";
        cout << '\n';
        flag = 1;
        return ;
    }
    int t1 = q[l], t2 = q[l + 1];
    xuan[x] = 1;
    l += 2;
    q[++r] = t1 ^ t2;
    dfs(x + 1);
    l -= 2;
    r--;
    q[l] = t1, q[l + 1] = t2;
    if(flag)
        return ;
    t1 = q[r], t2 = q[r - 1];
    r -= 2;
    q[--l] = t1 ^ t2;
    xuan[x] = 2;
    dfs(x + 1);
    r += 2;
    l++;
    q[r] = t1, q[r - 1] = t2;
}

void work()
{
    insert();
    flag = 0;
    int sum1 = 0, sum2 = 0;
    for(int i = 1; i <= n; i++)
        sum1 ^= a[i];
    for(int i = 1; i <= m; i++)
        sum2 ^= b[i];
    if(sum1 != sum2)
    {
        cout << "No\n";
        return ;
    }
    if(c == 3)
    {
        cout << "Yes\n";
        for(int i = 1; i <= n - m; i++)
            cout << "1 ";
        cout << '\n';
        return ;
    }
    l = 125, r = 124;
    for(int i = 1; i <= n; i++)
        q[++r] = a[i];
    dfs(1);
    if(!flag)
        cout << "No\n";
}

signed main()
{
    freopen("night.out", "w", stdout);
    freopen("night.in", "r", stdin);
    ios::sync_with_stdio(0);
    cout.tie(0);
    cin.tie(0);
    cin >> c >> T;
    while(T--)
        work();
}

//一马当先