#include <bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define pii pair<int, int>
#define vi vector<int>
#define vpii vector<pair<int, int>
#define pb push_back
#define m_p make_pair
#define fi first
#define se second
#define pcnt __builtin_popcountll
using namespace std;
const int inf = (sizeof(int) == 4 ? 0x3f3f3f3f : 0x3f3f3f3f3f3f3f3f);
const int mod = 998244353;
const ld eps = 1e-9;
ll ksm(ll a, int b)
{
    ll t = 1;
    while (b)
    {
        if (b & 1) t = t * a % mod;
        a = a * a % mod, b >>= 1;
    }
    return t;
}
int calc(int n, int m)
{
    if (m < n) return m * (m + 1) / 2;
    return m * (m + 1) / 2 - (m - n + 1) * (m - n + 2) / 2;
}
int calc2(int n, int m)
{
    if (m < n) return 0;
    return (m - n + 1) * (m - n + 2) / 2;
}
bool dp[210][5010][2];
array<int, 3> p[210][5010][2];
signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, T;
    cin >> c >> T;
    while (T--)
    {
        int n, k;
        string s;
        cin >> n >> k >> s;
        if (c <= 3)
        {
            bool flag = false;
            for (int m = n; m <= 15; m++)
            {
                for (int o = 0; o < (1 << m); o++)
                {
                    string t = "";
                    for (int i = 0; i < m; i++)
                    {
                        if ((o >> i) & 1) t += "1";
                        else t += "0";
                    }
                    if (t.find(s) == t.npos) continue;
                    int cnt = 0;
                    for (int i = 0; i < m; i++) for (int j = 1; i + j <= m; j++) if (t.substr(i, j) < s) cnt++;
                    if (cnt == k)
                    {
                        flag = true;
                        cout << t << '\n';
                        break;
                    }
                }
                if (flag) break;
            }
            if (!flag) cout << "Impossible" << '\n';
            continue;
        }
        if (s == "0")
        {
            if (k == 0) cout << s << '\n';
            else cout << "Impossible" << '\n';
            continue;
        }
        if (4 <= c && c <= 6)
        {
            if (n * (n + 1) / 2 - 1 > k)
            {
                cout << "Impossible" << '\n';
                continue;
            }
            memset(dp, false, sizeof(dp));
            memset(p, 0, sizeof(p));
            int x = 0;
            if (k <= 200)
            {
                for (int i = 1; i <= k; i++) if (calc(n, i) <= k) dp[i][calc(n, i)][(i >= n)] = true;
            }
            else
            {
                while (calc(n, x + 1) <= k) x++;
                x -= 3;
                k -= calc(n, x);
                for (int i = x; i <= x + 3; i++) dp[i - x][calc(n, i) - calc(n, x)][(i >= n)] = true;
            }
            bool flag = false;
            for (int i = 1; i <= k; i++)
            {
                if (dp[i][k][1])
                {
                    flag = true;
                    int a = i, b = k, c = 1;
                    string t = "";
                    while (p[a][b][c] != (array<int, 3>){0, 0, 0})
                    {
                        auto [A, B, C] = p[a][b][c];
                        for (int j = 1; j <= a - A; j++) t += (j == a - A ? "1" : "0");
                        a = A, b = B, c = C;
                    }
                    for (int j = 1; j <= x + a; j++) t += "0";
                    reverse(t.begin(), t.end());
                    cout << t << '\n';
                    break;
                }
                for (int j = 0; j <= k; j++) for (int op = 0; op < 2; op++)
                {
                    if (!dp[i][j][op]) continue;
                    for (int l = 1; i + l + 1 <= k; l++)
                    {
                        if (j + calc(n, l) <= k)
                        {
                            dp[i + l + 1][j + calc(n, l)][op | (l >= n)] = true;
                            p[i + l + 1][j + calc(n, l)][op | (l >= n)] = {i, j, op};
                        }
                    }
                }
            }
            if (!flag) cout << "Impossible" << '\n';
            continue;
        }
        if (7 <= c && c <= 9)
        {
            if (n * (n + 1) / 2 - 1 > k)
            {
                cout << "Impossible" << '\n';
                continue;
            }
            int m = n;
            while (calc(n, m + 1) <= k && m <= 100) m++;
            int kk = m * (m + 1) / 2 - k;
            memset(dp, false, sizeof(dp));
            for (int i = 1; i <= m; i++) if (calc2(n, i) <= kk) dp[i][calc2(n, i)][(i >= n)] = true;
            bool flag = false;
            int mn = m + 1;
            string ans = "";
            for (int i = 1; i <= m + 1; i++) ans += "1";
            for (int i = 1; i < ans.size(); i++)
            {
                for (int j = i; j < ans.size(); j++)
                {
                    int kkk = j * (j + 1) / 2 - k;
                    if (kkk > 0 && dp[i][kkk][1])
                    {
                        flag = true;
                        int a = i, b = kkk, c = 1;
                        string t = "";
                        while (p[a][b][c] != (array<int, 3>){0, 0, 0})
                        {
                            auto [A, B, C] = p[a][b][c];
                            for (int j = 1; j <= a - A; j++) t += (j == a - A ? "0" : "1");
                            a = A, b = B, c = C;
                        }
                        for (int j = 1; j <= a; j++) t += "1";
                        reverse(t.begin(), t.end());
                        for (int kkkk = i + 1; kkkk <= j; kkkk++) t += "0";
                        ans = t;
                        break;
                    }
                }
                for (int j = 0; j <= kk; j++) for (int op = 0; op < 2; op++)
                {
                    if (!dp[i][j][op]) continue;
                    for (int l = 1; i + l + 1 < ans.size(); l++)
                    {
                        if (j + calc2(n, l) <= kk)
                        {
                            dp[i + l + 1][j + calc2(n, l)][op | (l >= n)] = true;
                            p[i + l + 1][j + calc2(n, l)][op | (l >= n)] = {i, j, op};
                        }
                    }
                }
            }
            if (flag) cout << ans << '\n';
            else cout << "Impossible" << '\n';
            continue;
        }
    }
    return 0;
}