bool stamem;

#include <iostream>
using namespace std;

#define MAXK 2005

int Tid;

int n, k;

string s;

void solvea()
{
    string t;
    for (int l = n; l <= 15; l++)
    {
        for (int i = 0; i < (1 << l); i++)
        {
            t = string();
            for (int j = 0; j < l; j++)
            {
                t.push_back('0' + ((i >> j) & 1));
            }
            bool ok = false;
            for (int u = 0; u + n <= l; u++)
            {
                if (t.substr(u, n) == s)
                {
                    ok = true;
                    break;
                }
            }
            if (!ok)
            {
                continue;
            }
            int cnt = 0;
            for (int u = 0; u < l; u++)
            {
                for (int v = 1; u + v <= l; v++)
                {
                    cnt += t.substr(u, v) < s;
                }
            }
            if (cnt == k)
            {
                cout << t << '\n';
                return;
            }
        }
    }
    cout << "Impossible\n";
}

namespace SLVB
{
    int C(int x)
    {
        return x * (x - 1) / 2;
    }
    int calc(int x)
    {
        if (x >= n)
        {
            return C(x + 1) - C(x + 2 - n);
        }
        return C(x + 1);
    }

    int dp[MAXK], fr[MAXK];
}

void solveb()
{
    using namespace SLVB;
    if (s == "0")
    {
        cout << "Impossible\n";
        return;
    }
    for (int i = 1; i <= k; i++)
    {
        dp[i] = 1e5;
    }
    dp[0] = 0;
    for (int i = 0; i < k; i++)
    {
        for (int j = i ? 1 : n; i + calc(j) <= k; j++)
        {
            int u = i + calc(j), v = dp[i] + j + 1;
            if (dp[u] > v)
            {
                dp[u] = v;
                fr[u] = j;
            }
        }
    }
    if (dp[k] == 1e5)
    {
        cout << "Impossible\n";
        return;
    }
    string t;
    for (int i = k; i; i -= calc(fr[i]))
    {
        t += string(fr[i], '0') + '1';
    }
    t.pop_back();
    cout << t << '\n';
}

namespace SLVC
{
    constexpr int LEN = 70; // remember to check
    constexpr int MAXL = 3005;

    int len;
    int rk;

    int calc(int x, int p)
    {
        if (x < n)
        {
            return 0;
        }
        else
        {
            return (2 * len - 2 * p - x - n + 4) * (x - n + 1) / 2;
        }
    }

    bool ok[LEN][MAXL][2];
    struct Item
    {
        int i, k, x;
    } fr[LEN][MAXL][2];

    bool chk()
    {
        for (int i = 0; i <= len; i++)
        {
            for (int j = 0; j <= rk; j++)
            {
                ok[i][j][0] = ok[i][j][1] = 0;
            }
        }
        ok[0][0][0] = 1;
        for (int i = 0; i < len; i++)
        {
            for (int j = 0; j <= rk; j++)
            {
                for (int x : {0, 1})
                {
                    if (!ok[i][j][x])
                    {
                        continue;
                    }
                    for (int k = 0; i + k + 1 <= len; k++)
                    {
                        int c = j + calc(k, i + 1);
                        if (c > rk)
                        {
                            continue;
                        }
                        ok[i + k + 1][c][max<int>(x, k >= n)] = true;
                        fr[i + k + 1][c][max<int>(x, k >= n)] = Item{
                            i, k, x
                        };
                    }
                    {
                        int k = len - i;
                        int c = j + calc(k, i + 1);
                        if (c == rk)
                        {
                            ok[len][rk][max<int>(x, k >= n)] = true;
                            fr[len][rk][max<int>(x, k >= n)] = Item{
                                i, k, x
                            };
                        }
                    }
                }
            }
        }
        if (!ok[len][rk][1])
        {
            return false;
        }
        string t;
        for (int i = len, j = rk, k = 1; i;)
        {
            Item cur = fr[i][j][k];
            if (i - cur.k != cur.i)
            {
                t += '0';
            }
            t += string(cur.k, '1');
            i = cur.i;
            j -= calc(cur.k, i + 1);
            k = cur.x;
        }
        cout << string(t.rbegin(), t.rend()) << '\n';
        return true;
    }
}

void solvec()
{
    using namespace SLVC;
    for (len = n; len < LEN; len++)
    {
        rk = len * (len + 1) / 2 - k;
        if (rk < 0)
        {
            continue;
        }
        if (chk())
        {
            return;
        }
    }
    cout << "Impossible\n";
}

void solve()
{
    cin >> n >> k >> s;
    if (Tid <= 3)
    {
        return solvea();
    }
    if (Tid <= 6)
    {
        return solveb();
    }
    if (Tid <= 9)
    {
        return solvec();
    }
    cout << "Impossible\n";
}

bool endmem;
int main()
{
    #ifdef OFFLINE
    fprintf(stderr, "%.3fMiB\n", abs(&stamem - &endmem) / 1048576.);
    #endif
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int t;
    cin >> Tid >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}
