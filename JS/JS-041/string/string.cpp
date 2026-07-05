#include<bits/stdc++.h>
#define M 205
using namespace std;
namespace sub45
{
    int n, k;
    string s;
    int calc(string s, string t)
    {
        int cnt = 0;
        for(int i = 0; i < t.size(); i++) for(int j = 1; i + j - 1 < t.size(); j++) if(t.substr(i, j) < s) cnt++;
        return cnt;
    }
    int seq[M], tot;
    int nxt(int x)
    {
        if(x < n - 1) return x + 1;
        return n - 1;
    }
    bitset<2005> dp[1005][1005];
    struct node{
        int i, j, x, y;
    };
    vector<node> fr[1005][1005];
    void mk(int i, int j, int k)
    {
        if(i == n)
        {
            for(int i = 1; i <= n; i++) cout << 0;
            cout << '\n';
            return;
        }
        for(auto t : fr[i][j]) if(k >= t.x)
        {
            if(dp[t.i][t.j][k - t.x])
            {
                cout << t.y;
                mk(t.i, t.j, k - t.x);
                return;
            }
        }
    }
    void all0()
    {
        if(n == 2)
        {
            for(int i = 1; i <= k; i++) cout << 0;
            cout << '\n';
            return;
        }
        for(int i = 0; i < 1005; i++) for(int j = 0; j < 1005; j++) dp[i][j].reset(), fr[i][j].clear();
        dp[n][n][n * (n + 1) / 2 - 1] = 1;
        for(int i = n; i < 1005; i++) for(int j = 0; j <= i; j++)
        {
            if(dp[i][j][k] == 1)
            {
                //cout << i << '\n';
                mk(i, j, k);
                return;
            }
            // 0
            int nj = j + 1, nx = nxt(j);
            dp[i + 1][nj] |= (dp[i][j] << nx);
            fr[i + 1][nj].push_back((node){i, j, nx, 0});
            // 1
            nj = 0, nx = 0;
            dp[i + 1][nj] |= (dp[i][j] << nx);
            fr[i + 1][nj].push_back((node){i, j, nx, 1});
        }
        /*
        int rem = k - s.size() * (s.size() + 1) / 2 + 1;
        //cout << rem << '\n';
        seq[tot = 1] = s.size();
        while(rem)
        {
            if(nxt(seq[tot]) <= rem) rem -= nxt(seq[tot]), seq[tot]++;
            else
            {
                seq[++tot] = 1;
                rem--;
            }
            //cout << tot << ' ' << seq[tot] << ' ' << rem << ' ' << k << '\n';
        }
        int cc = 0;
        for(int i = 1; i <= tot; i++)
        {
            for(int j = 1; j <= seq[i]; j++) cout << 0, cc++;
            if(i != tot) cout << 1, cc++;
        }
        cout << cc << '\n';
        cout << '\n';*/
    }
    bitset<2005> f[155][155][2][2];
    struct Node{
        int i, j, x, y, w;
    };
    vector<Node> v[155][155][2][2];
    string res;
    void print(int i, int j, int k, int l, int w)
    {
        if(i == 0)
        {
            cout << '\n';
            return;
        }
        for(auto t : v[i][j][l][w]) if(k >= t.x)
        {
            if(f[t.i][t.j][l ^ 1][t.w][k - t.x])
            {
                for(int cc = 1; cc <= i - t.i; cc++) cout << t.y;// res += (char)(t.y + '0');
                print(t.i, t.j, k - t.x, l ^ 1, t.w);
                return;
            }
        }
    }
    void solve()
    {
        cin >> n >> k;
        cin >> s;
        if(n == 1 && s[0] == '0')
        {
            cout << "Impossible\n";
            return;
        }
        if(calc(s, s) > k)
        {
            cout << "Impossible\n";
            return;
        }
        if(s[s.size() - 1] == '0')
        {
            all0();
            return;
        }
        //cout << n << ' ' << "AAA\n";
        int ps = -1;
        while(s[ps + 1] == '0') ps++;
        ps++;
        auto ccc0 = [&](int i, int len, int j)
        {
            int tot = (i + 1 + i + len) * len / 2;
            if(ps == 0) return tot;
            int lst = min(i + len, i + ps - 1);
            tot -= (lst - i) * i;
            if(i + ps <= i + len)
            {
                if(j >= n - ps) tot -= (i - (n - ps) + 1);
            }
            return tot;
        };
        auto ccc1 = [&](int i, int len)
        {
            if(ps >= 1) return 0;
            int tot = (i + 1 + i + len) * len / 2;
            if(len < n) return tot;
            tot -= (len - n + 1) * (i + 1 + i + len - n + 1) / 2;
            return tot;
        };
        //cout << "CCC: " << ccc1(0, 1) << '\n';
        for(int i = 0; i < 155; i++) for(int j = 0; j < 155; j++) for(int l : {0, 1}) for(int k : {0, 1}) f[i][j][l][k].reset(), v[i][j][l][k].clear();
        int lim = 300;
        f[0][0][0][0][0] = f[0][0][1][0][0] = 1;
        for(int i = 0; i < 155; i++) for(int j = (i == 0 ? 0 : 1); j <= i; j++) for(int l : {0, 1}) for(int w : {0, 1})
        {
            if(w && f[i][j][l][w][k])
            {
                //res = "";
                print(i, j, k, l, w);
                //cout << calc(s, res) << '\n';
                //assert(calc(s, res) == k);
                //cout << i << ' ' << j << ' ' << l << ' ' << w << ' ' << k << '\n';
                return;
            }
            for(int len = 1; len + i < 155; len++)
            {
                if(l == 0)
                {
                    int ni = i + len, nj = len, nl = (l ^ 1), x = ccc1(i, len), nw = w;
                    if(ps == 0 && len >= n) nw = 1;
                    f[ni][nj][nl][nw] |= (f[i][j][l][w] << x);
                    v[ni][nj][nl][nw].push_back({i, j, x, 1, w});
                }
                else
                {
                    int ni = i + len, nj = len, nl = (l ^ 1), x = ccc0(i, len, j), nw = (j >= n - ps && len >= ps) | w;
                    f[ni][nj][nl][nw] |= (f[i][j][l][w] << x);
                    v[ni][nj][nl][nw].push_back({i, j, x, 0, w});
                }
            }
        }
        cout << "Impossible\n";
    }
}
namespace sub15
{
    int n, k;
    string s;
    int calc(string s, string t)
    {
        int cnt = 0;
        for(int i = 0; i < t.size(); i++) for(int j = 1; i + j - 1 < t.size(); j++) if(t.substr(i, j) < s) cnt++;
        return cnt;
    }
    bool chk(string t, string s)
    {
        for(int i = 0; i + s.size() - 1 < t.size(); i++) if(t.substr(i, s.size()) == s) return 1;
        return 0;
    }
    void solve()
    {
        cin >> n >> k >> s;
        if(n == 1 && s[0] == '0')
        {
            cout << "Impossible\n";
            return;
        }
        if(calc(s, s) > k)
        {
            cout << "Impossible\n";
            return;
        }
        bool fl = 0;
        for(int j = n; j <= 15; j++)
        {
            for(int S = 0; S < (1 << j); S++)
            {
                string t = "";
                for(int k = 0; k < j; k++) t += (char)(((S >> k) & 1) + '0');
                if(calc(s, t) == k && chk(t, s))
                {
                    cout << t << '\n';
                    fl = 1;
                    break;
                }
            }
            if(fl) break;
        }
        if(!fl) cout << "Impossible\n";
        //cout << fl << '\n';
    }
}
signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, T;
    cin >> c >> T;
    if(c >= 4 && c <= 12)
    {
        while(T--) sub45::solve();
    }
    else
    {
        while(T--) sub15::solve();
    }
    return 0;
}
