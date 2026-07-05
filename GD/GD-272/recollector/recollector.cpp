/*
太棒啦，妈妈，我在正赛里默出了 NTT！！！
可惜 TM 的还跑不过暴力卷积。。。
啊啊啊啊啊啊啊啊啊，为什么我不会乘法逆！！！

int lst = 0;
vector<int> rev, tmp;
void build(int l, int r)
{
    if (r - l < 4)
    {
        return;
    }
    int m = (l + r + 1) / 2;
    int i = l, j = m;
    for (int k = l; k < r; k += 2)
    {
        tmp[i++] = rev[k];
        tmp[j++] = rev[k + 1];
    }
    copy(tmp.begin() + l, tmp.begin() + r, rev.begin() + l);
    build(l, m), build(m, r);
}
void ntt(int lim, vector<int> &a, int op)
{
    if (lim != lst)
    {
        rev.resize(lim), tmp.resize(lim);
        iota(rev.begin(), rev.end(), 0);
        build(0, lim);
    }
    for (int i = 0; i < lim; ++i)
    {
        if (i < rev[i])
        {
            swap(a[i], a[rev[i]]);
        }
    }
    for (int len = 2; len <= lim; len <<= 1)
    {
        int hf = len >> 1;
        for (int i = 0; i < lim; i += len)
        {
            int w = 1, dlt = qpow(op == 1 ? 3 : 332748118, (MOD - 1) / len);
            for (int j = 0; j < hf; ++j, w *= dlt)
            {
                int u = a[i + j], v = a[i + j + hf] * w % MOD;
                AM(a[i + j] = u + v);
                DM(a[i + j + hf] = u - v);
            }
        }
    }
    if (op != 1)
    {
        int inv = qpow(lim);
        for (int i = 0; i < lim; ++i)
        {
            M(a[i] *= inv);
        }
    }
}
*/
#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
#define int ull

const int MOD = 998244353;
inline int &M(int &x) { return x %= MOD; }
inline int &AM(int &x) { return x >= MOD ? x -= MOD : x; }

int qpow(int a, int b = MOD - 2)
{
    int res = 1;
    while (b)
    {
        if (b & 1)
        {
            M(res *= a);
        }
        M(a *= a), b /= 2;
    }
    return res;
}

signed main()
{
#ifndef QWQ
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
#endif
    cin.tie(0)->sync_with_stdio(0);

    vector<int> invv(10005);
    for (int i = 1; i <= 10004; ++i)
    {
        invv[i] = qpow(i);
    }

    int c, T;
    cin >> c >> T;
    for (int RP = 0; RP < T; ++RP)
    {
        int n;
        cin >> n;

        // f = g * h
        vector<unsigned __int128> tmp(n + 1);
        auto mul = [&](vector<int> &f, vector<int> &g, vector<int> &h)
        {
            fill(tmp.begin(), tmp.end(), 0);
            for (int i = 0; i <= n; ++i)
            {
                int x = g[i];
                auto tp = tmp.begin() + i;
                if (x)
                {
                    for (int j = 0, n_i = n - i; j <= n_i; ++j)
                    {
                        int y = h[j];
                        if (y)
                        {
                            tp[j] += x * y;
                        }
                    }
                }
            }
            for (int i = 0; i <= n; ++i)
            {
                f[i] = tmp[i] % MOD;
            }
        };

        vector<vector<int>> g(n + 1);
        for (int i = 1, u, v; i < n; ++i)
        {
            cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
        }
        int ans = 0;
        vector<int> siz(n + 1, 1);
        vector<vector<int>> f(n + 1, vector<int>(n + 1));
        auto dfs = [&](auto &&dfs, int u, int ft) -> void
        {
            int deg = 0;
            vector<int> son;
            for (int v : g[u])
            {
                if (v != ft)
                {
                    dfs(dfs, v, u);
                    siz[u] += siz[v];
                    ++deg, son.push_back(v);
                }
            }
            if (!deg)
            {
                f[u][1] = 1;
                return;
            }
            if (deg == 1)
            {
                int v = son[0];
                for (int i = 1; i <= n; ++i)
                {
                    f[u][i] = f[v][i - 1];
                }
                return;
            }
            vector<vector<int>> pre(deg, vector<int>(n + 1));
            vector<vector<int>> suf(deg, vector<int>(n + 1));
            pre[0] = f[son[0]];
            for (int i = 1; i < deg - 1; ++i)
            {
                mul(pre[i], pre[i - 1], f[son[i]]);
            }
            suf[deg - 1] = f[son[deg - 1]];
            for (int i = deg - 2; i; --i)
            {
                mul(suf[i], suf[i + 1], f[son[i]]);
            }
            for (int _ = 0; _ < deg; ++_)
            {
                int v = son[_];
                vector<int> q(n + 1);
                if (_ == 0)
                {
                    q = suf[_ + 1];
                }
                else if (_ == deg - 1)
                {
                    q = pre[_ - 1];
                }
                else
                {
                    mul(q, pre[_ - 1], suf[_ + 1]);
                }
                int sum = 0;
                for (int i = 1; i <= n; ++i)
                {
                    int x = f[v][i] * i % MOD;
                    if (x)
                    {
                        for (int j = 0, n_i = n - i; j <= n_i; ++j)
                        {
                            int y = q[j];
                            if (y)
                            {
                                int chooseme = x * y % MOD * invv[i + j] % MOD;
                                AM(f[u][i + 1] += chooseme);
                                AM(sum += chooseme);
                            }
                        }
                    }
                }
                // cerr << u << '-' << v << ' ' << sum << ' ' << siz[u] - 1 - siz[v] << '\n';
                M(ans += sum * (siz[u] - 1 - siz[v]));
            }
        };
        dfs(dfs, 1, 0);
        cout << ans << '\n';
    }

    cerr << clock() << '\n';
    return 0;
}