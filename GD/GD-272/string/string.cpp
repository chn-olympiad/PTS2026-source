#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int ll

// woshishabimoshenmeSAMtamashi01chuanaaaaaaaaaaa
// struct SAM
// {
//     struct nde
//     {
//         signed len = 0, link = -1;
//         signed nxt[26] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
//     };
//     vector<nde> st;
//     int lst;
//     SAM(int n) { st.reserve(2 * n + 5), st.emplace_back(), lst = 0; }
//     void push_back(char ch)
//     {
//         int p = lst, cur = st.size(), c = ch - 'a';
//         st.emplace_back(), st[cur].len = st[p].len + 1;
//         lst = cur;
//         while (~p && !~st[p].nxt[c])
//         {
//             st[p].nxt[c] = cur, p = st[p].link;
//         }
//         if (!~p)
//         {
//             st[cur].link = 0;
//             return;
//         }
//         int q = st[p].nxt[c];
//         if (st[q].len == st[p].len + 1)
//         {
//             st[cur].link = q;
//         }
//         else
//         {
//             int clone = st.size();
//             st.emplace_back(st[q]);
//             st[clone].len = st[p].len + 1;
//             while (~p && st[p].nxt[c] == q)
//             {
//                 st[p].nxt[c] = clone, p = st[p].link;
//             }
//             st[q].link = st[cur].link = clone;
//         }
//     }
// };

signed main()
{
#ifndef QWQ
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
#endif
    cin.tie(0)->sync_with_stdio(0);

    int c, T;
    cin >> c >> T;
    for (int RP = 0; RP < T; ++RP)
    {
        int n, k;
        cin >> n >> k;
        string s;
        cin >> s;
        if (1 <= c && c <= 3)
        {
            for (int m = n; m <= 15; ++m)
            {
                const int full = 1 << m;
                string t(m, '0');
                for (int st = 0; st < full; ++st)
                {
                    for (int i = 0; i < m; ++i)
                    {
                        t[i] = (st >> i & 1) ? '1' : '0';
                    }
                    int cnt = 0, flag = 0;
                    for (int i = 0; i < m && cnt <= k; ++i)
                    {
                        for (int j = i; j < m && cnt <= k; ++j)
                        {
                            string str = t.substr(i, j - i + 1);
                            if (str < s)
                            {
                                ++cnt;
                            }
                            else if (str == s)
                            {
                                flag = 1;
                            }
                        }
                    }
                    if (cnt == k && flag)
                    {
                        cout << t << '\n';
                        m = 16, k = -1;
                        break;
                    }
                }
            }
            if (~k)
            {
                cout << "Impossible\n";
            }
            continue;
        }
        if (!count(s.begin(), s.end(), '1'))
        {
            if (n == 1)
            {
                if (k)
                {
                    cout << "Impossible\n";
                }
                else
                {
                    cout << 0 << '\n';
                }
                continue;
            }
            vector<int> a(1);
            for (int i = 1, v = 0; i <= 3001; ++i)
            {
                v += min(i, n - 1);
                if (v > k)
                {
                    break;
                }
                a.push_back(v);
            }
            int m = a.size() - 1;
            vector<int> f(k + 1, 1e18);
            vector<vector<int>> g(m + 1, vector<int>(k + 1));
            f[0] = 0;
            for (int i = 1; i <= m; ++i)
            {
                for (int j = a[i]; j <= k; ++j)
                {
                    if (f[j] <= f[j - a[i]] + i)
                    {
                        g[i][j] = -1;
                    }
                    else
                    {
                        g[i][j] = 1;
                        f[j] = f[j - a[i]] + i;
                    }
                }
            }
            if (f[k] > 1e15)
            {
                cout << "Impossible\n";
            }
            else
            {
                int x = k, flag = 0;
                string t;
                for (int i = m; i; --i)
                {
                    while (g[i][x] == 1)
                    {
                        if (i >= n)
                        {
                            flag = 1;
                        }
                        if (x != k)
                        {
                            t += '1';
                        }
                        t += string(i, '0');
                        x -= a[i];
                    }
                }
                if (flag)
                {
                    cout << t << '\n';
                }
                else
                {
                    cout << "Impossible\n";
                }
            }
        }
    }

    cerr << clock() << '\n';
    return 0;
}