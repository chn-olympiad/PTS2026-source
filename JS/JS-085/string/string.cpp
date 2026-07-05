#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll count_cnt(string &t, string &s)
{
    if (t.find(s) == string::npos)
        return -1;
    ll cnt = 0;
    for (int i = 0; i < t.size(); i++)
    {
        string tmp = "";
        for (int j = i; j < t.size(); j++)
        {
            tmp += t[j];
            if (tmp >= s)
                break;
            cnt++;
        }
    }
    return cnt;
}
namespace brute
{
    int n, k;
    string s;
    void solve()
    {
        cin >> n >> k >> s;
        for (int len = 1; len <= 15; len++)
        {
            for (int S = 0; S < 1 << len; S++)
            {
                string t = "";
                for (int j = 0; j < len; j++)
                    t += char('0' + (S >> j & 1));
                if (count_cnt(t, s) == k)
                    return cout << t << '\n', void();
            }
        }
        cout << "Impossible" << '\n';
    }
};
namespace all0
{
    int n, k;
    string s;
    vector<tuple<int, int>> a[3020];
    int dis[3020];
    int pre[3020];
    int LEN[3020];
    void solve()
    {
        // memset(f, 0, sizeof(f));
        // memset(trans, 0, sizeof(trans));
        for (int i = 0; i < 3020; i++)
            a[i].clear();
        memset(dis, 0x3f, sizeof(dis));
        memset(pre, -1, sizeof(pre));
        memset(LEN, -1, sizeof(LEN));
        cin >> n >> k >> s;
        ll min_cnt = n * (n + 1) / 2 - 1;
        if (min_cnt > k)
            return cout << "Impossible" << '\n', void();
        if (n == 1)
        {
            if (k)
                return cout << "Impossible" << '\n', void();
            cout << s << '\n';
            return;
        }
        ll cnt = 0;
        int mn = 2 * k;
        // for (int len = 1;; len++)
        // {
        //     if (len < n)
        //         cnt += len;
        //     else
        //         cnt += n - 1;
        //     if (cnt > 3000)
        //         break;
        //     f[len][cnt] = 1;
        //     trans[len][cnt] = len;
        //     if (cnt == k)
        //         mn = min(mn, len);
        //     // if (len == 330 && cnt == 1965)
        //     //     cerr << "debug: " << 0 << ' ' << 0 << ' ' << len << ' ' << cnt << '\n';
        // }
        for (int j = 0; j <= 3000; j++)
        {
            ll cnt = 0;
            for (int len = 1;; len++)
            {
                if (len < n)
                    cnt += len;
                else
                    cnt += n - 1;
                if (cnt + j > 3000)
                    break;
                if (!j)
                {
                    if (len >= n)
                        a[j].emplace_back(cnt + j, len);
                }
                else
                    a[j].emplace_back(cnt + j, (1 + len));
            }
        }
        priority_queue<tuple<int, int>, vector<tuple<int, int>>, greater<>> q;
        q.emplace(dis[0] = 0, 0);
        while (!q.empty())
        {
            auto [d, u] = q.top();
            q.pop();
            if (dis[u] != d)
                continue;
            for (auto [v, w] : a[u])
            {
                if (dis[v] > dis[u] + w)
                    q.emplace(dis[v] = dis[u] + w, v), pre[v] = u, LEN[v] = w;
            }
        }
        // cout << dis[k] << '\n';
        int u = k;
        while (u)
        {
            int len = LEN[u];
            for (int t = 1; t <= (pre[u] ? len - 1 : len); t++)
                cout << 0;
            u = pre[u];
            if (u)
                cout << 1;
        }
        cout << '\n';
        // for (int i = 1; i <= 6000; i++)
        // {
        //     if (i >= mn)
        //         break;
        //     for (int j = 0; j <= 3000; j++)
        //     {
        //         if (!f[i][j])
        //             continue;
        //         ll cnt = 0;
        //         for (int len = 1;; len++)
        //         {
        //             if (len < n)
        //                 cnt += len;
        //             else
        //                 cnt += n - 1;
        //             if (cnt + j > 3000)
        //                 break;
        //             f[i + (1 + len)][cnt + j] = 1;
        //             trans[i + (1 + len)][cnt + j] = len;
        //             if (cnt + j == k)
        //                 mn = min(mn, i + (1 + len));
        //             // if (i + (1 + len) == 330 && cnt + j == 1965)
        //             //     cerr << "debug: " << i << ' ' << j << ' ' << len << ' ' << cnt << '\n';
        //         }
        //     }
        // }
        // int i = mn;
        // int j = k;
        // cerr << mn << '\n';
        // while (i)
        // {
        //     // cout << i << ' ' << j << ' ' << f[i][j] << '\n';
        //     int len = trans[i][j];
        //     ll cnt = 0;
        //     for (int t = 1; t <= len; t++)
        //     {
        //         if (t < n)
        //             cnt += t;
        //         else
        //             cnt += n - 1;
        //         cout << 0;
        //     }
        //     i -= len;
        //     j -= cnt;
        //     if (i)
        //         cout << 1, i--;
        //     // cout << '\n';
        //     // cout << "cost: " << len << ' ' << cnt << '\n';
        //     // cout << i << ' ' << j << ' ' << f[i][j] << '\n';
        // }
        // cout << '\n';
    }
};
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    // {
    //     string t = "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
    //     string s = "000000";
    //     cout << count_cnt(t, s) << '\n';
    //     return 0;
    // }
    int c, t;
    cin >> c >> t;
    while (t--)
    {
        if (c <= 3)
            brute::solve();
        else if (c <= 6)
            all0::solve();
    }
    return 0;
}