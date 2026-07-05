#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, m, a[1010], b[1010], c[1010];

int ans[1010], t[1010], s[1010];

bool dfs(int x)
{
    if(x == n - m + 1)
    {
        for(int i = 1;i <= n;i++)c[i + 500] = a[i];
        int pos = 500;
        for(int i = 1;i <= n - m;i++)
        {
            if(t[i] == 1)c[pos + n - i + 2] = c[pos + 1] ^ c[pos + 2], pos += 2;
            else c[pos] = c[pos + n - i + 1] ^ c[pos + n - i], pos--;
        }
        for(int i = 1;i <= m;i++)if(c[pos + i] != b[i])return 0;
        for(int i = 1;i <= n - m;i++)ans[i] = t[i];
        return 1;
    }
    t[x] = 1;
    if(dfs(x + 1))return 1;
    t[x] = 2;
    if(dfs(x + 1))return 1;
    return 0;
}

void solve1()
{
    if(!dfs(1))cout << "No\n";
    else
    {
        cout << "Yes\n";
        for(int i = 1;i <= n - m;i++)cout << ans[i] << ' ';
        cout << "\n";
    }
    return;
}

void solve2()
{
    int sum = 0;
    for(int i = 1;i <= n;i++)sum ^= a[i];
    for(int i = 1;i <= m;i++)sum ^= b[i];
    if(sum)cout << "No\n";
    else
    {
        cout << "Yes\n";
        for(int i = 1;i <= n - m;i++)cout << "1 ";
        cout << '\n';
    }
    return;
}

// void solve3()
// {
//     for(int i = 1;i <= n;i++)s[i] = s[i - 1] ^ a[i];
//     if(s[n] != )
//     for(int i = 1;i <= n;i++)
//     {
//         for(int j = i;j <= n;j++)
//         {
//             if((j - i + 1) % 3 == 0)continue;
//             if(s[i - 1] ^ s[j] == b[1])
//             {
//                 cout << "Yes\n";

//             }
//             if(s[i - 1] ^ s[j] == b[2])
//             {
                
//             }
//         }
//     }
//     cout << "No\n";
//     return;
// }

signed main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    while(T--)
    {
        cin >> n >> m;
        for(int i = 1;i <= n;i++)cin >> a[i];
        for(int i = 1;i <= m;i++)cin >> b[i];
        if(c == 1 || c == 2)solve1();
        else if(c == 3)solve2();
        else
        {
            cout << "No\n";
        }
        // if(c <= 6 && c >= 4)solve3();
    }
    return 0;
}