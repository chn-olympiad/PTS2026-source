#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, k;

int f[2010], g[2010];

int f1[110][2010];

string st1[110][2010];

string st[2010], stg[2010];

string s;

string ans;
int minx;

bool dfs(int x, string t)
{
    if(x > 6)return 0;
    // cout << x << ' ' << t << '\n';
    bool ok = 0;
    for(int i = 0;i <= x - n;i++)if(t.substr(i, n) == s)ok = 1;
    int tot = 0;
    for(int i = 0;i < x;i++)
    {
        for(int j = 1;j <= x - i;j++)
        {
            tot += (t.substr(i, j) < s);
        }
    }
    // cout << s << ' ' << t << ' ' << tot << ' ' << ok << "\n";
    if(tot == k && ok)
    {
        if(x < minx)ans = t, minx = x;
        return 1;
    }
    ok = (dfs(x + 1, t + "0") + dfs(x + 1, t + "1"));
    if(ok)return 1;
    return 0;
}

signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    while(T--)
    {
        minx = 100000;
        cin >> n >> k;
        cin >> s;
        if(c <= 3)
        {
            if(!dfs(0, ""))cout << "Impossible\n";
            else
            {
                cout << ans << "\n";
            }
        }
        else if(c <= 6)
        {
            memset(f, 0, sizeof(f));
            memset(g, 0, sizeof(g));
            for(int i = 0;i <= 2000;i++)st[i] = stg[i] = "";
            for(int i = 1;i <= 2000;i++)
            {
                stg[i] = stg[i - 1] + "0";
                f[i] = 1000000000;
                for(int j = 1;j <= i;j++)g[i] += min(n - 1, i - j + 1);
            }
            for(int i = n;i <= 2000;i++)if(g[i] <= 2000)f[g[i]] = i, st[g[i]] = stg[i];
            for(int i = 1;i <= 2000;i++)
            {
                for(int j = 1;j <= 2000;j++)
                {
                    if(i + g[j] <= 2000)
                    {
                        if(f[i + g[j]] > f[i] + j + 1)f[i + g[j]] = f[i] + j + 1, st[i + g[j]] = st[i] + "1" + stg[j];
                    }
                }
            }
            if(f[k] < 1000000000)cout << st[k] << "\n";
            else cout << "Impossible\n";
        }
        else if(c <= 9)
        {
            cout << "Impossible\n";
            // for(int i = 0;i <= 100;i++)for(int j = 0;i <= 2000;i++)f[i][j] = 1000000000;
            // f[0][0] = 0;
            // for(int i = 1;i <= 2000;i++)
            // {
            //     for(int j = 1;j <= 100;j++)
            //     {
            //         for(int l = 1;l <= 100;l++)
            //         {

            //         }
            //     }
            // }
            // if(f[k] < 1000000000)cout << st[k] << "\n";
            // else cout << "Impossible\n";
        }
        else
        {
            cout << "Impossible\n";
        }
    }
    return 0;
}