#include<bits/stdc++.h>
using namespace std;
int n, k, p;
const int MAXN = 2e3 + 10;
const int inf = 0x3f3f3f3f;
char s[MAXN];
pair<int, int> w[MAXN * 2][2][2];
int solve(int i, int p)
{
    if (!p) return 0;
    if (i <= p) return i * (i + 1) / 2;
    return p * (p + 1) / 2 + (i - p) * p;
}
int getw(int i, int j)
{
    int s = solve(i, p - (n == p)) + max(0, min(i, p) * min(j, n - p) - 1);
    if (p == 0) 
    {
        if (i == 0) s = solve(i + j, n - 1);
        else s = solve(i + j, n);
    }
    if (s > k) return inf;
    //cout << i << ' ' << j << ' ' << s << '\n'; 
    return s;          
}
void print(int x, int y)
{
    for(int i = 0; i < x; ++i) cout << "0";
    for(int i = 0; i < y; ++i) cout << "1";
}
int dp[MAXN][2][2], pre[MAXN][2][2], prei[MAXN][2][2], prej[MAXN][2][2], ff[MAXN][2][2];
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int c, T;
    cin >> c >> T;
    while (T--)
    {
        cin >> n >> k;
        cin >> (s + 1);
        p = 0;
        while (p < n && s[p + 1] != '1') ++p; 
        //cout << p << '\n';
        for(int i = 0; i <= k; ++i) for(int u = 0; u < 2; ++u) for(int v = 0; v < 2; ++v) w[i][u][v] = {0, 0};
        for(int i = 0; i <= k; ++i)
        {
            for(int j = 0; j <= k; ++j)
            {
                if (i + j == 0) continue; 
                int s = getw(i, j);
                if (s == inf) continue;
                //cout << i << ' ' << j << ' ' << s << '\n';
                if (w[s][!i][!!j].first + w[s][!i][!!j].second == 0 || w[s][!i][!!j].first + w[s][!i][!!j].second > i + j)
                {
                    w[s][!i][!!j].first = i;
                    w[s][!i][!!j].second = j;
                }
            } 
        }
        //for(int i = 1; i <= k; ++i) cout << i << ' ' << w[i].first << ' ' << w[i].second << '\n';
        memset(dp, 0x3f, sizeof dp);
        dp[0][0][0] = 0;
        dp[0][1][0] = 0;
        for(int i = 0; i <= k; ++i)
        {
            for(int u = 0; u < 2; ++u)
            {
                for(int v = 0; v < 2; ++v)
                {
                    int t = w[i][u][v].first + w[i][u][v].second;
                    if (t == 0) continue;
                    bool f = (w[i][u][v].first >= p && w[i][u][v].second >= n - p);
                    //cout << i << ' ' << u << ' ' << v << ' ' << w[i][u][v].first << ' ' << w[i][u][v].second << ' ' << f << '\n';
                    for(int j = k; j >= i; --j)
                    {
                        for(int o = 0; o < 2; ++o)
                        {
                            for(int c = 0; c <= (o | f); ++c)
                            {
                                if (dp[j - i][!u][o] + t < dp[j][v][c]) 
                                {
                                    dp[j][v][c] = dp[j - i][!u][o] + t;
                                    //cout << o << ' ' << f << ' ' << c << '\n';
                                    //cout << j << ' ' << v << ' ' << c << ' ' << dp[j][v][c] << '\n';
                                    pre[j][v][c] = j - i;
                                    prei[j][v][c] = w[i][u][v].first;
                                    prej[j][v][c] = w[i][u][v].second;
                                    ff[j][v][c] = o;
                                }
                            }
                        }
                        
                    }
                }
            }
        }
        // for(int i = 1; i <= k; ++i)
        // {
        //     for(int u = 0; u < 2; ++u)
        //     {
        //         for(int v = 0; v < 2; ++v) cout << i << ' ' << u << ' ' << v << ' ' << dp[i][u][v] << '\n';
        //     }
        // }
        //cout << inf << '\n';
        if (dp[k][0][1] == inf && dp[k][1][1] == inf)
        {
            cout << "Impossible\n";
            continue;
        }
        int u = k, f, c = 1;
        if (dp[k][0][1] < dp[k][1][1]) f = 0;
        else f = 1;
        vector<pair<int, int>> tmp;
        while (u || c)
        {
            tmp.push_back({prei[u][f][c], prej[u][f][c]});
            //cerr << u << ' ' << f << ' ' << c << '\n';
            //cerr << pre[u][f][c] << ' ' << prei[u][f][c] << ' ' << prej[u][f][c] << ' ' << ff[u][f][c] << ' ' << '\n';
            int uu = pre[u][f][c];
            int cc = ff[u][f][c];
            f = !!prei[u][f][c];
            u = uu;
            c = cc;
        }
        reverse(tmp.begin(), tmp.end());
        for(auto t : tmp) print(t.first, t.second);
        cout << '\n';
    }
    return 0;
}