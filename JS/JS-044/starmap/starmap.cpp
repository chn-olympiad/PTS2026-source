#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

using arr = array<int, 3>;

constexpr int maxn = 500 + 5;

int c;

void init(int c, int t)
{
    ::c = c;
    return;
}

using bit = bitset<153>;

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    int gu = 0;
    {
        vector<bitset<maxn> > a(n + 1);
        for (int i=0;i<m;++i)
        {
            a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
        }
        if (k % 2 == 0)
        {
            gu = n * (n - 1) / 2;
        }
        else
        {
            int ans = 0;
            for (int i=1;i<=n;++i)
            {
                int x = a[i].count();
                if (x % 2 == (n - 1) % 2) ans += n - 1;
                else ans += n - 2;
            }
            gu = ans / 2;
        }
    }
    if (1 <= c && c <= 4)
    {
        vector<vector<int> > id(n, vector<int>(n));
        for (int i=0,k=0;i<n;++i)
            for (int j=i+1;j<n;++j)
                id[i][j] = k++;
        auto tran = [&](int s)
        {
            bit d;
            d.reset();
            for (int i=0;i<n;++i)
                if (s >> i & 1)
                    for (int j=i+1;j<n;++j)
                        if (s >> j & 1)
                            d.set(id[i][j]);
            return d;
        };
        int lim = n * (n - 1) / 2;
        vector<bit> a(lim), b(lim);
        vector<int> c(lim);
        bit d; d.reset();
        int cnt = 0;
        for (int s=0;s<(1<<n);++s)
            if (__builtin_popcount(s) == k)
            {
                bit x = tran(s);
                bit y; y.reset();
                for (int i=0;i<lim;++i)
                    if (x[i])
                    {
                        if (d[i])
                        {
                            x ^= a[i];
                            y ^= b[i];
                        }
                        else
                        {
                            d[i] = 1;
                            c[cnt] = s;
                            y[cnt] = 1;
                            a[i] = x;
                            b[i] = y;
                            ++cnt;
                            break;
                        }
                    }
            }
        bit x; x.reset();
        for (int i=0;i<m;++i)
        {
            x.set(id[u[i] - 1][v[i] - 1]);
        }
        bit y; y.reset();
        for (int i=0;i<lim;++i)
        {
            if (!x[i] && d[i]) x ^= a[i], y ^= b[i];
        }
        vector<int> vec;
        for (int t=0;;++t)
        {
            int o = 0;
            for (int s=0;s<(1<<n);++s) if (__builtin_popcount(s) == k)
            {
                bit y = tran(s);
                if (x.count() < (x ^ y).count()) o = 1, x ^= y, vec.emplace_back(s);
            }
            if (!o) break;
        }
        report(x.count());
        for (int i=0;i<lim;++i)
            if (y[i]) vec.emplace_back(c[i]);
        while (vec.size() > p) vec.pop_back();
        for (int i : vec)
        {
            vector<int> z;
            for (int j=0;j<n;++j)
                if (i >> j & 1)
                    z.emplace_back(j + 1);
            invert(z);
        }
        return;
    }
    if (5 <= c && c <= 7)
    {
        int ans = 0;
        vector<bitset<maxn> > a(n + 1);
        vector<vector<int> > res;
        for (int i=0;i<m;++i)
        {
            a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
        }
        for (int i=1;i<=n;++i)
        {
            vector<int> s;
            for (int j=1;j<=n;++j)
                if (j != i && !a[i][j]) s.emplace_back(j);
            for (int j=1;j<s.size();j+=2)
            {
                int x = s[j - 1], y = s[j];
                a[i].flip(x); a[i].flip(y);
                a[x].flip(i); a[y].flip(i);
                a[x].flip(y); a[y].flip(x);
                res.emplace_back(vector<int> {i, x, y});
            }
        }
        for (int i=1;i<=n;++i) ans += a[i].count();
        report(ans / 2);
        for (auto x : res) invert(x);
        return;
    }
    report(gu);
}
