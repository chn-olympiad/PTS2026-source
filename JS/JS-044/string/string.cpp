#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
constexpr int maxn = 3000 + 10;
int calc(string t, string s)
{
    int cnt = 0;
    for (int i=0;i<t.size();++i)
    {
        int p = i;
        for (int j=0;j<s.size()&&p<t.size();++j)
        {
            if (t[p] == s[j] && j + 1 < s.size()) ++cnt, ++p;
            else
            {
                if (t[p] < s[j]) cnt += t.size() - p;
                break;
            }
        }
    }
    return cnt;
}
void solve1()
{
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    string ans;
    for (int x=0;x<15;++x)
        for (int y=0;y<15;++y)
            if (x + y + s.size() <= 15 && (!ans.size() || x + y + s.size() < ans.size()))
            {
                int o = 0;
                for (int u=0;!o&&u<(1<<x);++u)
                    for (int v=0;v<(1<<y);++v)
                    {
                        string t;
                        for (int i=0;i<x;++i) t.push_back(u >> i & 1 ? '1' : '0');
                        t += s;
                        for (int i=0;i<y;++i) t.push_back(v >> i & 1 ? '1' : '0');
                        if (calc(t, s) == k)
                        {
                            o = 1;
                            ans = t;
                            break;
                        }
                    }
            }
    if (!ans.size()) ans = "Impossible";
    cout << ans << '\n';
}
int dp[maxn], to[maxn];
void solve0(int n, int k, string s)
{
    memset(dp, 0x3f, sizeof(dp));
    for (int i=n;i<maxn;++i)
    {
        int x = n * (n + 1) / 2 - 1 + (i - n) * (n - 1);
        if (x > k) continue;
        dp[x] = i;
        to[x] = 0;
    }
    for (int i=0;i<=k;++i)
    {
        for (int j=1;j<n;++j)
        {
            int y = j * (j + 1) / 2;
            if (i + y > k) continue;
            if (dp[i + y] > dp[i] + j + 1)
            {
                dp[i + y] = dp[i] + j + 1;
                to[i + y] = i;
            }
        }
    }
    if (dp[k] == 0x3f3f3f3f) return cout << "Impossible\n", void();
    string t;
    int x = k;
    while (x)
    {
        int y = dp[x] - dp[to[x]];
        if (to[x]) t += string(y - 1, '0') + "1";
        else t += string(dp[x], '0');
        x = to[x];
    }
    cout << t << '\n';
    // assert(calc(t, s) == k);
}
constexpr int lim = 80;
void solve()
{
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    if (s == string(s.size(), '0')) return solve0(n, k, s);
    string ans;
    for (int x=0;x<=15;++x)
        for (int y=0;y<=15;++y)
            if (x + y <= 10 && (!ans.size() || x + y + s.size() < ans.size()))
            {
                for (int u=0;u<(1<<x);++u)
                    if (!x || (u & 1))
                        for (int v=0;v<(1<<y);++v)
                            if (!y || (v & (1 << y - 1)))
                            {
                                for (int p=0;p<lim;++p)
                                {
                                    if (ans.size() && x + y + p + s.size() > ans.size()) break;
                                    string t(p, '0');
                                    for (int i=0;i<x;++i) t.push_back(u >> i & 1 ? '1' : '0');
                                    t += s;
                                    for (int i=0;i<y;++i) t.push_back(v >> i & 1 ? '1' : '0');
                                    int cnt = 0, co = 0;
                                    vector<int> f(lim);
                                    for (int i=0;i<t.size();++i)
                                    {
                                        int p = i;
                                        for (int j=0;j<s.size();++j)
                                        {
                                            if (p >= t.size())
                                            {
                                                for (int x=1;j+x-1<s.size();++x)
                                                    if (s[j + x - 1] == '0')
                                                    {
                                                        ++f[x];
                                                    }
                                                    else
                                                    {
                                                        for (; x < lim; ++x) ++f[x];
                                                        break;
                                                    }
                                                break;
                                            }
                                            if (t[p] == s[j] && j + 1 < s.size()) ++cnt, ++p;
                                            else
                                            {
                                                if (t[p] < s[j]) cnt -= p, co += 1;
                                                break;
                                            }
                                        }
                                    }
                                    if (cnt + (t.size()) * co > k) break;
                                    for (int q=0;q<lim;++q)
                                    {
                                        if (ans.size() && t.size() + q > ans.size()) break;
                                        if (q) f[q] += f[q - 1];
                                        if (cnt + q * (q + 1) / 2 + (t.size() + q) * co + f[q] == k)
                                        {
                                            ans = t + string(q, '0');
                                            break;
                                        }
                                    }
                                }
                            }
            }
    for (int x=0;x<=15;++x)
        for (int y=0;y<=15;++y)
            if (x + y <= 10 && (!ans.size() || x + y + s.size() < ans.size()))
            {
                for (int u=0;u<(1<<x);++u)
                    if (!x || (u & 1))
                        for (int v=0;v<(1<<y);++v)
                            if (!y || (v & (1 << y - 1)))
                            {
                                for (int p=0;p<lim;++p)
                                {
                                    if (ans.size() && x + y + p + s.size() > ans.size()) break;
                                    string t;
                                    for (int i=x-1;i>=0;--i) t.push_back(u >> i & 1 ? '1' : '0');
                                    t += string(p, '0') + s;
                                    for (int i=0;i<y;++i) t.push_back(v >> i & 1 ? '1' : '0');
                                    int cnt = 0, co = 0;
                                    vector<int> f(lim);
                                    for (int i=0;i<t.size();++i)
                                    {
                                        int p = i;
                                        for (int j=0;j<s.size();++j)
                                        {
                                            if (p >= t.size())
                                            {
                                                for (int x=1;j+x-1<s.size();++x)
                                                    if (s[j + x - 1] == '0')
                                                    {
                                                        ++f[x];
                                                    }
                                                    else
                                                    {
                                                        for (; x < lim; ++x) ++f[x];
                                                        break;
                                                    }
                                                break;
                                            }
                                            if (t[p] == s[j] && j + 1 < s.size()) ++cnt, ++p;
                                            else
                                            {
                                                if (t[p] < s[j]) cnt -= p, co += 1;
                                                break;
                                            }
                                        }
                                    }
                                    if (cnt + (t.size()) * co > k) break;
                                    for (int q=0;q<lim;++q)
                                    {
                                        if (ans.size() && t.size() + q > ans.size()) break;
                                        if (q) f[q] += f[q - 1];
                                        if (cnt + q * (q + 1) / 2 + (t.size() + q) * co + f[q] == k)
                                        {
                                            ans = t + string(q, '0');
                                            break;
                                        }
                                    }
                                }
                            }
            }
    if (!ans.size()) ans = "Impossible";
    // else assert(calc(ans, s) == k);
    cout << ans << '\n';
}
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c, t;
    cin >> c >> t;
    if (1 <= c && c <= 3)
    {
        while (t--) solve1();
    }
    else
    {
        while (t--) solve();
    }
    return 0;
}