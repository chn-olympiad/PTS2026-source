#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>

#define int long long
#define endl "\n"

using namespace std;

constexpr int M = 998244353;

inline int qpow(int a, int b)
{
    int ans = 1;
    while (b)
    {
        if (b & 1)
            ans = ans * a % M;
        a = a * a % M;
        b >>= 1;
    }
    return ans;
}
inline int inv(int a)
{
    return qpow(a, M - 2);
}

void dfs0(vector<vector<int>> &tr,
          int u, int p,
          vector<int> &pa, vector<int> &ord,
          vector<int> &chcnt, vector<int> &sub)
{
    pa[u] = p;
    ord.push_back(u);
    chcnt[u] = 0;
    sub[u] = 1;
    for (auto &&v : tr[u])
    {
        if (v == p)
            continue;
        dfs0(tr, v, u, pa, ord, chcnt, sub);
        sub[u] += sub[v];
        ++chcnt[u];
    }
}

void allchoice(int n, vector<vector<int>> &tr,
               int u, int p, int idx,
               vector<int> &choice,
               vector<vector<int>> &dp,
               vector<int> &ep)
{
    if (idx >= tr[u].size())
    {
        int cur = 1, sum = 0;
        for (int i = 0; i < idx; ++i)
        {
            if (choice[i] == -1)
                continue;
            cur = cur * dp[tr[u][i]][choice[i]] % M;
            sum += choice[i];
        }
        cur = cur * inv(sum) % M;
        for (int i = 0; i < idx; ++i)
        {
            if (choice[i] == -1)
                continue;
            dp[u][choice[i] + 1] += cur * choice[i] % M;
            dp[u][choice[i] + 1] %= M;
            ep[tr[u][i]] += cur * choice[i] % M;
            ep[tr[u][i]] %= M;
        }
        return;
    }
    if (tr[u][idx] == p)
    {
        choice.push_back(-1);
        allchoice(n, tr, u, p, idx + 1, choice, dp, ep);
        choice.pop_back();
        return;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (dp[tr[u][idx]][i] == 0)
            continue;
        choice.push_back(i);
        allchoice(n, tr, u, p, idx + 1, choice, dp, ep);
        choice.pop_back();
    }
}

void solve0()
{
    int n;
    cin >> n;
    vector<vector<int>> tr(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }

    vector<int> pa(n + 1), ord, chcnt(n + 1), sub(n + 1);
    ord.reserve(n + 1);
    dfs0(tr, 1, 0, pa, ord, chcnt, sub);
    reverse(ord.begin(), ord.end());

    vector<vector<int>> dp(n + 1, vector<int>(n + 1));
    vector<int> ep(n + 1);
    int ans = 0;
    for (auto &&u : ord)
    {
        if (chcnt[u] == 0)
        {
            dp[u][1] = 1;
            continue;
        }
        vector<int> choice;
        choice.reserve(tr[u].size());
        allchoice(n, tr, u, pa[u], 0, choice, dp, ep);
    }
    for (int i = 2; i <= n; ++i)
    {
        ans = (ans + (1LL - ep[i]) * sub[i] % M) % M;
    }
    ans = (ans % M + M) % M;
    cout << ans << endl;
}

void dfs1(vector<vector<int>> &tr,
          int u, int p,
          vector<int> &pa, vector<int> &ord,
          vector<vector<int>> &ch,
          vector<int> &sub)
{
    pa[u] = p;
    ord.push_back(u);
    sub[u] = 1;
    for (auto &&v : tr[u])
    {
        if (v == p)
            continue;
        dfs1(tr, v, u, pa, ord, ch, sub);
        sub[u] += sub[v];
        ch[u].push_back(v);
    }
}

void solve1()
{
    int n;
    cin >> n;
    vector<vector<int>> tr(n + 1), ch(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }

    vector<int> pa(n + 1), ord, sub(n + 1);
    ord.reserve(n + 1);
    dfs1(tr, 1, 0, pa, ord, ch, sub);
    reverse(ord.begin(), ord.end());

    vector<vector<int>> dp(n + 1, vector<int>(2));
    vector<int> dp2(n + 1);
    int ans = 0;
    for (auto &&u : ord)
    {
        if (ch[u].size() == 0)
        {
            dp[u][1] = 1;
            continue;
        }
        if (ch[u].size() == 1)
        {
            swap(dp[u], dp[ch[u][0]]);
            dp[u].insert(dp[u].begin(), 0);
            dp2[ch[u][0]] = 1;
            continue;
        }
        for (int i = 0; i < ch[u].size(); ++i)
        {
            vector<int> dp3;
            for (int j = 0; j < ch[u].size(); ++j)
            {
                if (j == i)
                    continue;
                int v = ch[u][j];
                if (dp3.empty())
                {
                    dp3 = dp[v];
                    continue;
                }
                vector<int> dp4(dp3.size() + dp[v].size() - 1);
                for (int k = 1; k < dp[v].size(); ++k)
                {
                    if (dp[v][k] == 0)
                        continue;
                    for (int l = 1; l < dp3.size(); ++l)
                    {
                        dp4[k + l] += dp[v][k] * dp3[l];
                        dp4[k + l] %= M;
                    }
                }
                swap(dp3, dp4);
            }
            while (dp[u].size() <= dp[ch[u][i]].size())
            {
                dp[u].emplace_back();
            }
            for (int k = 1; k < dp[ch[u][i]].size(); ++k)
            {
                if (dp[ch[u][i]][k] == 0)
                    continue;
                for (int l = 1; l < dp3.size(); ++l)
                {
                    if (dp3[l] == 0)
                        continue;
                    dp[u][k + 1] += dp[ch[u][i]][k] * dp3[l] % M * k % M * inv(k + l) % M;
                    dp[u][k + 1] %= M;
                    dp2[ch[u][i]] += dp[ch[u][i]][k] * dp3[l] % M * k % M * inv(k + l) % M;
                    dp2[ch[u][i]] %= M;
                }
            }
        }
    }
    for (int i = 2; i <= n; ++i)
    {
        ans = (ans + (1LL - dp2[i]) * sub[i] % M) % M;
    }
    ans = (ans % M + M) % M;
    cout << ans << endl;
}

struct form
{
    vector<int> a;
    int p;
};
inline void swap(form &a, form &b)
{
    swap(a.a, b.a);
    swap(a.p, b.p);
}
inline void mul(form &a, form &b, form &c)
{
    c.p = a.p + b.p;
    c.a.clear();
    c.a.resize(a.a.size() + b.a.size() - 1);
    for (int i = 0; i < a.a.size(); ++i)
    {
        for (int j = 0; j < b.a.size(); ++j)
        {
            c.a[i + j] = (c.a[i + j] + a.a[i] * b.a[j]) % M;
        }
    }
}

void solve2()
{
    int n;
    cin >> n;
    vector<vector<int>> tr(n + 1), ch(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }

    vector<int> pa(n + 1), ord, sub(n + 1);
    ord.reserve(n + 1);
    dfs1(tr, 1, 0, pa, ord, ch, sub);
    reverse(ord.begin(), ord.end());

    vector<form> dp(n + 1);
    vector<int> dp2(n + 1);
    int ans = 0;
    for (auto &&u : ord)
    {
        if (ch[u].size() == 0)
        {
            dp[u].a.push_back(1);
            dp[u].p = 1;
            continue;
        }
        if (ch[u].size() == 1)
        {
            int v0 = ch[u][0];
            swap(dp[u], dp[v0]);
            ++dp[u].p;
            dp2[v0] = 1;
            continue;
        }
        int mnp = n * 2 + 1, len = 0;
        for (auto &&v : ch[u])
        {
            mnp = min(mnp, dp[v].p);
            len = max(len, (int)dp[v].a.size() + dp[v].p);
        }
        dp[u].p = mnp + 1;
        dp[u].a.resize(len - mnp);
        for (auto &&v : ch[u])
        {
            bool flag = false;
            form dp3;
            for (auto &&w : ch[u])
            {
                if (v == w)
                    continue;
                if (!flag)
                {
                    flag = 1;
                    dp3 = dp[w];
                    continue;
                }
                form dp4;
                mul(dp[w], dp3, dp4);
                swap(dp3, dp4);
            }
            int bias = dp[v].p - dp[u].p + 1;
            for (int i = 0; i < dp[v].a.size(); ++i)
            {
                if (dp[v].a[i] == 0)
                    continue;
                for (int j = 0; j < dp3.a.size(); ++j)
                {
                    if (dp3.a[j] == 0)
                        continue;
                    int x =
                        dp[v].a[i] * dp3.a[j] % M *
                        (i + dp[v].p) % M *
                        inv(i + dp[v].p + j + dp3.p) % M;
                    dp[u].a[i + bias] = (dp[u].a[i + bias] + x) % M;
                    dp2[v] = (dp2[v] + x) % M;
                }
            }
        }
    }
    for (int i = 2; i <= n; ++i)
    {
        ans = (ans + (1LL - dp2[i]) * sub[i] % M) % M;
    }
    ans = (ans % M + M) % M;
    cout << ans << endl;
}

inline void div(form &a, form &b, form &c)
{
    c.p = a.p - b.p;
    c.a.clear();
    // c.a.reserve(a.a.size());
    vector<int> v(a.a);
    for (int i = a.a.size() - 1; i >= 0; --i)
    {
        int bh = i - b.a.size() + 1;
        if (bh < 0)
            break;
        int x = v[i], y = b.a.back();
        if (x == 0)
        {
            c.a.push_back(0);
            continue;
        }
        int k = x * inv(y) % M;
        for (int j = 0; j < b.a.size(); ++j)
        {
            v[bh + j] = (v[bh + j] + M - b.a[j] * k) % M;
        }
        c.a.push_back(k);
    }
    reverse(c.a.begin(), c.a.end());
}

void solve3()
{
    int n;
    cin >> n;
    vector<vector<int>> tr(n + 1), ch(n + 1);
    for (int i = 0; i < n - 1; ++i)
    {
        int u, v;
        cin >> u >> v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }

    vector<int> pa(n + 1), ord, sub(n + 1);
    ord.reserve(n + 1);
    dfs1(tr, 1, 0, pa, ord, ch, sub);
    reverse(ord.begin(), ord.end());

    vector<form> dp(n + 1);
    vector<int> dp2(n + 1);
    int ans = 0;
    for (auto &&u : ord)
    {
        if (ch[u].size() == 0)
        {
            dp[u].a.push_back(1);
            dp[u].p = 1;
            continue;
        }
        if (ch[u].size() == 1)
        {
            int v0 = ch[u][0];
            swap(dp[u], dp[v0]);
            ++dp[u].p;
            dp2[v0] = 1;
            continue;
        }
        int mnp = n * 2 + 1, len = 0;
        for (auto &&v : ch[u])
        {
            mnp = min(mnp, dp[v].p);
            len = max(len, (int)dp[v].a.size() + dp[v].p);
        }
        dp[u].p = mnp + 1;
        dp[u].a.resize(len - mnp);
        bool flag = false;
        form dp5;
        for (auto &&v : ch[u])
        {
            if (!flag)
            {
                flag = 1;
                dp5 = dp[v];
                continue;
            }
            form dp4;
            mul(dp[v], dp5, dp4);
            swap(dp5, dp4);
        }
        for (auto &&v : ch[u])
        {
            form dp3;
            div(dp5, dp[v], dp3);
            int bias = dp[v].p - dp[u].p + 1;
            for (int i = 0; i < dp[v].a.size(); ++i)
            {
                if (dp[v].a[i] == 0)
                    continue;
                for (int j = 0; j < dp3.a.size(); ++j)
                {
                    if (dp3.a[j] == 0)
                        continue;
                    int x =
                        dp[v].a[i] * dp3.a[j] % M *
                        (i + dp[v].p) % M *
                        inv(i + dp[v].p + j + dp3.p) % M;
                    dp[u].a[i + bias] = (dp[u].a[i + bias] + x) % M;
                    dp2[v] = (dp2[v] + x) % M;
                }
            }
        }
    }
    for (int i = 2; i <= n; ++i)
    {
        ans = (ans + (1LL - dp2[i]) * sub[i] % M) % M;
    }
    ans = (ans % M + M) % M;
    cout << ans << endl;
}

void solve(int c)
{
    solve2();
}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int c, T;
    cin >> c >> T;
    while (T--)
    {
        solve(c);
    }

    return 0;
}