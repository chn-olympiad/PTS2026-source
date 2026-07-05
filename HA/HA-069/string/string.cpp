#include <bits/stdc++.h>

using namespace std;

#define log(...) fprintf(stderr, __VA_ARGS__)

const int N = 60, K = 2e3 + 10;

int n, k, C;

void solve()
{
    cin >> n >> k;
    string s; cin >> s;
    if (s == string(n, '0'))
    {
        if (s == "0")
        {
            cout << "Impossible\n";
            return;
        }
        int f[K]{};
        memset(f, 0x3f, sizeof f);
        int from[K]{};
        auto count = [&](int a)
        {
            if (a < n) return a * (a + 1) / 2;
            // log("count(%d) = %d\n", a, (2 * a - n + 2) * (n - 1) / 2);
            return (2 * a - n + 2) * (n - 1) / 2;
        };
        for (int t = n; count(t) <= k; t++) f[count(t)] = t, from[count(t)] = t;
        for (int i = 0; i <= k; i++)
        {
            if (f[i] > 1e9) continue;
            for (int j = 1; i + count(j) <= k; j++)
            {
                int v = f[i] + 1 + j;
                if (v < f[i + count(j)]) f[i + count(j)] = v, from[i + count(j)] = j;     
            }
        }
        if (f[k] > 1e9)
        {
            cout << "Impossible\n";
            return;
        }
        int cur = k;
        string ans;
        while (cur)
        {
            int t = from[cur];
            ans += string(t, '0');
            if (cur == count(t)) break;
            ans += "1";
            cur -= count(t);
        }
        cout << ans << '\n';
    }
    else if (s == string(n, '1'))
    {
        int tmpk = k;
        bitset<K> f[K][N], g[K][N];
        f[0][0][0] = 1;
        for (int i = 0; i + 1 < K; i++)
        {
            for (int j = 0; j <= n; j++)
                if (g[i][j][k])
                {
                    int cg = 1;
                    string ans;
                    while (i > 0)
                    {
                            if (!j)
                            {
                                bool flag = false;
                                for (int lj = 0; lj <= n; lj++)
                                {
                                    if (f[i - 1][lj][k - i])
                                    {
                                        cg = 0;
                                        j = lj, k -= i;
                                        ans += "0";
                                        flag = 1;
                                        break;
                                    }
                                    else if (cg && g[i - 1][lj][k - i])
                                    {
                                        cg = 1;
                                        j = lj, k -= i;
                                        ans += "0";
                                        flag = 1;
                                        break;
                                    }
                                }
                                // assert(flag);
                            }
                            else
                            {
                                if (j == n)
                                {
                                    if (f[i - 1][n][k - (n - 1)])
                                    {
                                        cg = 0;
                                        j = n, k -= (n - 1);
                                        ans += "1";
                                    }
                                    else if (cg && g[i - 1][n][k - (n - 1)])
                                    {
                                        cg = 1;
                                        j = n, k -= (n - 1);
                                        ans += "1";
                                    }
                                    else if (f[i - 1][n - 1][k - (n - 1)])
                                    {
                                        cg = 0;
                                        j = n - 1, k -= (n - 1);
                                        ans += "1";
                                    }
                                    else if (cg && g[i - 1][n - 1][k - (n - 1)])
                                    {
                                        cg = 1;
                                        j = n - 1, k -= (n - 1);
                                        ans += "1";
                                    }
                                    // else assert(0);
                                }
                                else
                                {
                                    if (f[i - 1][j - 1][k - i])
                                    {
                                        cg = 0;
                                        j--, k -= i;
                                        ans += "1";
                                    }
                                    else if (cg && g[i - 1][j - 1][k - i])
                                    {
                                        cg = 1;
                                        j--, k -= i;
                                        ans += "1";
                                    }
                                    // else assert(0);
                                }
                                                
                            }
                        i--;
                    }
                    cout << ans << '\n';
                    return;
                }
            for (int j = 0; j <= n; j++)
            {
                f[i + 1][0] |= (f[i][j] << (i + 1)), g[i + 1][0] |= (g[i][j] << (i + 1));
                if (j + 1 < n) f[i + 1][j + 1] |= (f[i][j] << (i + 1)), g[i + 1][j + 1] |= (g[i][j] << (i + 1));
                else f[i + 1][n] |= (f[i][j] << (n - 1)), g[i + 1][n] |= (f[i][j] << (n - 1)), g[i + 1][n] |= (g[i][j] << (n - 1));
            }
        }
        cout << "Impossible\n";
        return;
    }
    else if (C <= 3)
    {
        for (int len = 1; len <= 15; len++)
        {
            for (int mask = 0; mask < (1 << len); mask++)
            {
                string t; for (int i = 0; i < len; i++) t.push_back(((mask >> i) & 1) + '0');
                int cnt = 0, fl = 0;
                for (int l = 0; l < len; l++)
                    for (int r = l; r < len; r++)
                        if (t.substr(l, r - l + 1) < s) cnt++;
                        else if (t.substr(l, r - l + 1) == s) fl = 1;
                if (cnt == k && fl == 1)
                {
                    cout << t << '\n';
                    return;
                }
            }
        }
        cout << "Impossible\n";
    }
}

signed main()
{
    int t; cin >> C >> t;
    while (t--) solve();
}
