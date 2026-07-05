#include<bits/stdc++.h>
#define rep(i, s, t) for(int i = (s); i <= (t); i ++)
#define per(i, s, t) for(int i = (s); i >= (t); i --)
using namespace std;
template<typename T> void chmin(T& x, T y) { x = min(x, y); }
template<typename T> void chmax(T& x, T y) { x = max(x, y); }
typedef long long ll;

const int N = 55, M = 2005;
// int f[M][M][N][M][2];
// tuple<int, int, int> f[M][M][N][M][2];
int c, n, k, nxt[N], to[N][2];
char s[N];

int calc(string t)
{
    int m = t.size(), ans = 0;
    bool res = 0;
    rep(i, 0, m - 1)
    {
        bool ok = i <= m - n;
        rep(j, 0, min(n - 1, m - 1 - i))
            if(t[i + j] != s[j])
            {
                ok = 0;
                if(t[i + j] < s[j])
                    ans += m - i - j;
                break;
            }
            else ans += (j < n - 1);
        res |= ok;
    }
    if(!res) return -1;
    return ans;
}

namespace SubA {
    void Main()
    {
        cin >> n >> k >> s;
        rep(d, n, 15)
        rep(i, 0, (1 << d) - 1)
        {
            string s;
            rep(j, 0, d - 1) s += ((i >> j) & 1) + '0';
            if(calc(s) == k)
                return cout << s << "\n", void();
        }
        cout << "Impossible\n";
    }
} ;

auto w = [](int x) {
    if(x < n) return x * (x + 1) / 2;
    else return n * (n - 1) / 2 + (x - n + 1) * (n - 1);
};

namespace SubB {
    int f[M];
    pair<int, int> g[M];
    void Main()
    {
        cin >> n >> k >> s;
        if(n == 1) return cout << "Impossible\n", void();
        memset(f, 0x3f, sizeof f);
        memset(g, 0, sizeof g);
        
        rep(i, n, k)
        {
            int j = w(i);
            if(j > k) break;
            f[j] = i;
            g[j] = {0, i};
        }
        rep(i, 0, k) if(f[i] < 1e9)
        {
            rep(j, 1, k)
            {
                int d = i + w(j);
                if(d <= k && f[d] > f[i] + j + 1)
                    f[d] = f[i] + j + 1, g[d] = {i, j};
            }
        }
        if(f[k] < 1e9)
        {
            string ans;
            for(int i = k; i; i = g[i].first)
            {
                // cerr << i << " " << g[i].first << endl;
                rep(j, 1, g[i].second) ans += '0';
                if(g[i].first) ans += '1';
            }
            reverse(ans.begin(), ans.end());
            cout << ans << "\n";
            // cerr << calc(ans) << " " << k << endl;
            // assert(calc(ans) == k);
        }
        else cout << "Impossible\n";
    }
}

namespace SubC {
    const int K = 205;
    int f[2][K][M][2];
    tuple<int, int, int, int> g[2][K][M][2];
    int S(int x) { return x * (x + 1) / 2; }
    void Main()
    {
        cin >> n >> k >> s;
        memset(f, 0x3f, sizeof f);
        f[0][0][0][0] = f[1][0][0][0] = 0;
        rep(i, 0, K - 1) rep(j, 0, k)
        {
            rep(u, 1, K - i - 1) rep(c, 0, 1)
            {
                int j2 = j + u * i + S(u);
                if(j2 <= k && i + u < K && f[1][i + u][j2][c] > f[0][i][j][c] + u)
                    f[1][i + u][j2][c] = f[0][i][j][c] + u, g[1][i + u][j2][c] = {i, j, u, c};
                
                j2 = j + w(u) + u * i;
                int u2 = i + min(u, n - 1), c2 = c || (u >= n);
                if(j2 <= k && u2 < K && f[0][u2][j2][c2] > f[1][i][j][c] + u)
                    f[0][u2][j2][c2] = f[1][i][j][c] + u, g[0][u2][j2][c2] = {i, j, u, c};
            }
        }
        int res = 1e9;
        rep(i, 0, K - 1) rep(t, 0, 1) chmin(res, f[t][i][k][1]);
        if(res == 1e9)
        {
            return cout << "Impossible\n", void();
        }
        rep(i, 0, K - 1) rep(t, 0, 1) if(f[t][i][k][1] == res)
        {
            string ans;
            for(int j = k, c = 1; i; )
            {
                int i2, j2, d;
                tie(i2, j2, d, c) = g[t][i][j][c];
                // cerr << i << " " << j << " " << c << " " << d << " " << t << endl;
                rep(o, 1, d) ans += (char)((t ^ 1) + '0');
                i = i2, j = j2; t ^= 1;
            }
            reverse(ans.begin(), ans.end());
            cout << ans << "\n";
            // cerr << calc(ans) << " " << k << endl;
            // assert(calc(ans) == k);
            return;
        }
    }
}

namespace SubD {
    void Main()
    {

    }
}

void solve()
{
    if(c >= 1 && c <= 3) return SubA::Main();
    if(c >= 4 && c <= 6) return SubB::Main();
    if(c >= 7 && c <= 9) return SubC::Main();
    // if(c >= 10 && c <= 12) return SubD::Main();

    // rep(i, 0, n + 1) nxt[i] = 0;
    // for(int i = 2, j = 0; i <= n; i ++)
    // {
    //     while(j && s[j + 1] != s[i]) j = nxt[j];
    //     if(s[j + 1] == s[i]) j ++;
    //     nxt[i] = j;
    // }
    // rep(i, 1, n) rep(o, 0, 1)
    // {
    //     to[i][j] = i;
    //     while(to[i][j] && s[to[i][j] + 1] != o + '0') to[i][j] = nxt[to[i][j]];
    //     if(s[to[i][j] + 1] == o + '0') to[i][j] ++;
    // }

    // memset(f, 0, sizeof f);
    // f[0][0][0][0] = 1;
    // int ans = 1e9;
    // rep(i, 1, M - 1)
    // {
    //     rep(j, 0, n) rep(t, 0, 1)
    //     {
    //         int nx = to[j][t];
    //         rep(u, 0, k) rep(o, 0, 1) if(f[i - 1][j][u][o])
    //         {
    //             int nu = u + ;
    //             f[i][nx][nu][o | (nx == n)] = 1;
    //             g[i][nx][nu][o | (nx == n)] = {j, u, o};
    //         }
    //     }
    //     rep(j, 0, n) rep(u, 0, k) rep(o, 0, 1)
    //         if(f[i][j][u][o] && u + g[j] == k)
    //         {
    //             cout << i << "\n";
    //             string ans;
    //             per(i2, i, 1)
    //             {

    //                 tie(j, u, o) = g[i2][j][u][o];
    //             }
    //             reverse(ans.begin(), ans.end());
    //             cout << ans << "\n";
    //             return;
    //         }
    // }
    // cout << "Impossible\n";
}

signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);cin.tie(0);
    int t; cin >> c >> t;
    while(t --) solve();

    return 0;
}