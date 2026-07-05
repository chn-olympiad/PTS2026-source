#include <bits/stdc++.h>
#define cyn cin
using namespace std;

int check(string s, string t)
{
    bool bl = 0;
    int r = 0;
    for (int i = 0; i < s.size(); i++)
        for (int j = 1; i + j <= s.size(); j++)
            if (s.substr(i, j) == t)
                bl = 1;
            else if (s.substr(i, j) < t)
                r++;
    if (bl)
        return r;
    else
        return -1;
}

void sva()
{
    int n, k, cnt;
    string t;
    cyn >> n >> k >> t;
    string s;
    for (int i = n; i <= 15; i++)
    {
        for (int j = 0; j < (1 << i); j++)
        {
            s = "";
            for (int k = 0; k < i; k++)
                if ((j >> k) & 1)
                    s += '1';
                else
                    s += '0';
            if (check(s, t) == k)
            {
                cout << s << "\n";
                return;
            }
        }
    }
    cout << "Impossible\n";
}

void svb()
{
    int n, k;
    string s;
    cyn >> n >> k >> s;
    k -= n * (n - 1) / 2 + n - 1;
    if (k < 0)
    {
        cout << "Impossible\n";
        return;
    }
    if (n == 1)
        if (k)
        {
            cout << "Impossible\n";
            return;
        }
        else
        {
            cout << "0\n";
            return;
        }
    int v[n + 1];
    v[1] = n - 1;
    for (int i = 2; i <= n; i++)
        v[i] = (i - 1) * (i - 2) / 2 + i - 1;
    int dp[k + 1], f[k + 1];
    memset(dp, 0x3f, sizeof dp);
    dp[0] = 0;
    for (int i = 1; i <= n; i++)
        for (int j = v[i]; j <= k; j++)
            if (dp[j - v[i]] + i < dp[j])
                dp[j] = dp[j - v[i]] + i,
                f[j] = i;
//    for (int i = 0; i <= k; i++)
//        cout << dp[i] << " ";
//    cout << endl;
//    for (int i = 0; i <= k; i++)
//        cout << f[i] << " ";
//    cout << endl;
    int it = k;
    while (it)
    {
        if (f[it] == 1)
            s = "0" + s;
        else
        {
            s += "1";
            for (int i = 1; i < f[it]; i++)
                s += "0";
        }
        it -= v[f[it]];
    }
    cout << s << "\n";
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cyn.tie(0);
    cout.tie(0);
    int c, t;
    cyn >> c >> t;
    if (c <= 3)
    {
        while (t--)
            sva();
        return 0;
    }
    if (c <= 6)
    {
        while (t--)
            svb();
        return 0;
    }
    return 0;
}
