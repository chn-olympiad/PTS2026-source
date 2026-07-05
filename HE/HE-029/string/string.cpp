#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>

using namespace std;

const int N = 510;

#define emp emplace_back

int s[N], t[N], n, ans = 0x3f3f3f3f, k, _ans[N];
namespace S1
{
    void check(int x)
    {
        int cnt = 0;
        int w = 0;
        for (int l = 1; l <= x; l++)
        {
            for (int r = l; r <= x; r++)
            {
                int flag = 0;
                for (int w = 1; w <= r - l + 1; w++)
                {
                    if (w > n && flag == 0) flag = 1;
                    else if (s[w] > t[l + w - 1]) flag = 1;
                    else if (s[w] < t[l + w - 1]) flag = -1;
                    if (flag) break;
                }
                if (r - l + 1 < n && flag == 0) flag = 1;
                if (flag == 1) ++cnt;
                if (r - l + 1 == n && flag == 0) w = 1;
            }
        }
        if (cnt == k && w)
        {
            ans = min(ans, x);
            if (x == ans)
            {
                for (int i = 1; i <= x; i++) _ans[i] = t[i];
            }
        }
    }

    void dfs(int x)
    {
        if (x == 16) return check(x - 1);
        check(x - 1);
        t[x] = 0;
        dfs(x + 1);
        t[x] = 1;
        dfs(x + 1);
    }

    void main()
    {
        ans = 0x3f3f3f3f;
        dfs(1);
        if (ans == 0x3f3f3f3f) cout << "Impossible\n";
        else
        {
            for (int i = 1; i <= ans; i++) cout << _ans[i];
            cout << '\n';
        }
    }
}

namespace S2
{
    bool dp[52][2010][2], tmp[52][2010][2];
    char pre1[2010][52][2010][2];
    short pre2[2010][52][2010][2];
    bool pre3[2010][52][2010][2];

    void main()
    {
        memset(dp, 0, sizeof(dp));
        dp[0][k][0] = 1;
        for (int i = 1; i <= k; i++)
        {
            memcpy(tmp, dp, sizeof(tmp));
            int f = 0, a = 0, b = 0, c = 0;
            for (int j = 0; j <= n; j++)
            {
                for (int w = 0; w <= k; w++)
                {
                    for (int op = 0; op <= 1; op++)
                    {
                        if (w >= min(j + 1, n - 1))
                        {
                            dp[min(j + 1, n)][w - min(j + 1, n - 1)][op | (j + 1 == n)] |= tmp[j][w][op];
                            if (tmp[j][w][op]) pre1[i][min(j + 1, n)][w - min(j + 1, n - 1)][op | (j + 1 == n)] = j, pre2[i][min(j + 1, n)][w - min(j + 1, n - 1)][op | (j + 1 == n)] = w, pre3[i][min(j + 1, n)][w - min(j + 1, n - 1)][op | (j + 1 == n)] = op;
                        }
                        dp[0][w][op] |= tmp[j][w][op];
                        if (tmp[j][w][op]) pre1[i][0][w][op] = j, pre2[i][0][w][op] = w, pre3[i][0][w][op] = op;
                    }
                }
            }
            for (int j = 0; j <= n; j++)
            {
                for (int w = 0; w <= 0; w++)
                {
                    for (int op = 1; op <= 1; op++)
                    {
                        if (dp[j][w][op]) {a = j, b = w, c = op, f = 1; break;}
                    }
                }
            }
            if (f)
            {
                ans = i;
                // cerr << i << ' ';
                while (1)
                {
                    if (a == 0) _ans[i] = 1;
                    else _ans[i] = 0;
                    int _a = a, _b = b, _c = c,
                    a = pre1[i][_a][_b][_c], b = pre2[i][_a][_b][_c], c = pre3[i][_a][_b][_c];
                    --i;
                    if (i == 0) break;
                }
                // cout << i << '\n';
                for (int i = 1; i <= ans; i++) cout << _ans[i];
                cout << '\n';
                return ;
            }
        }
        cout << "Impossible\n";
    }
}

signed main()
{
    freopen("data.in", "r", stdin); freopen("data.out", "w", stdout);
    freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
    ios :: sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int c, T; cin >> c >> T;
    while (T--)
    {
        cin >> n >> k;
        bool S2 = 1, S3 = 1;
        char ch;
        for (int i = 1; i <= n; i++) cin >> ch, s[i] = ch - '0', S2 &= s[i] == 0, S3 &= s[i] == 1;
        if (n <= 15 && k <= 200) S1::main();
        else if (S2) S2::main();
        else;
    }

    return 0;
}
