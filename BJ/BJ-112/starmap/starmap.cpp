#include <bits/stdc++.h>
#include "starmap.h"
#define vi vector<int>
#define pb push_back
using namespace std;
int cc;
void init(int c, int t)
{
    cc = c;
    return;
}
int d[510], f[510][510];
void solve(vi v)
{
    invert(v);
    for (auto i : v) for (auto j : v) f[i][j] ^= 1;
}
int id[20][20];
bitset<(1 << 8) + 10> pos[30];
int w[30], g[(1 << 8) + 10];
void starmap(int n, int m, int k, int p, vi u, vi v)
{
    for (int i = 1; i <= n; i++) d[i] = 0;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) f[i][j] = 0;
    for (int i = 0; i < m; i++) d[u[i]]++, d[v[i]]++, f[u[i]][v[i]] ^= 1, f[v[i]][u[i]] ^= 1;
    int ans = n * (n - 1);
    vi vec;
    for (int i = 1; i <= n; i++) if ((k & 1) && ((n - 1 - d[i]) & 1))
    {
        ans--;
        vec.pb(i);
    }
    for (int i = 1; i < vec.size(); i += 2) f[vec[i - 1]][vec[i]] ^= 1, f[vec[i]][vec[i - 1]] ^= 1;
    ans >>= 1;
    if (((k * (k - 1) / 2) % 2 == 0) && ((ans ^ m) & 1))
    {
        if (ans == n * (n - 1) / 2 && (k & 1))
        {
            ans -= 3;
            f[1][2] ^= 1, f[2][1] ^= 1;
            f[1][3] ^= 1, f[3][1] ^= 1;
            f[2][3] ^= 1, f[3][2] ^= 1;
        }
        else
        {
            ans--;
            if (k & 1)
            {
                f[vec[0]][vec[1]] ^= 1, f[vec[1]][vec[0]] ^= 1;
                int x = 1;
                while (x == vec[0] || x == vec[1]) x++;
                f[x][vec[0]] ^= 1, f[vec[0]][x] ^= 1;
                f[x][vec[1]] ^= 1, f[vec[1]][x] ^= 1;
            }
            else f[1][2] ^= 1, f[2][1] ^= 1;
        }
    }
    report(ans);
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (i != j) f[i][j] ^= 1;
    if (cc <= 2)
    {
        int tot = 0;
        for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) id[i][j] = tot++;
        for (int i = 0; i <= tot; i++)
        {
            w[i] = 0;
            pos[i].reset();
        }
        int A = 0;
        for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) if (f[i][j]) A |= (1 << id[i][j]);
        for (int o = 0; o < (1 << n); o++)
        {
            if (__builtin_popcount(o) != k) continue;
            g[o] = 0;
            for (int i = 1; i <= n; i++) if ((o >> i - 1) & 1) for (int j = i + 1; j <= n; j++) if ((o >> j - 1) & 1)
            {
                g[o] |= (1 << id[i][j]);
            }
            bitset<(1 << 8) + 10> p;
            p[o] = 1;
            bool flag = false;
            for (int i = tot - 1; i >= 0; i--)
            {
                if ((g[o] >> i) & 1)
                {
                    if (w[i]) g[o] ^= w[i], p ^= pos[i];
                    else w[i] = g[o], pos[i] = p;
                    flag = true;
                    break;
                }
            }
            if (!flag && A == 0)
            {
                for (int j = 0; j < (1 << n); j++) if (p[j])
                {
                    vi v;
                    for (int l = 1; l <= n; l++) if ((j >> l - 1) & 1) v.pb(l);
                    if (v.size() != k) return;
                    invert(v);
                }
                return;
            }
        }
        bitset<(1 << 8) + 10> p;
        for (int i = tot - 1; i >= 0; i--) if ((A >> i) & 1) A ^= w[i], p ^= pos[i];
        for (int j = 0; j < (1 << n); j++) if (p[j])
        {
            vi v;
            for (int l = 1; l <= n; l++) if ((j >> l - 1) & 1) v.pb(l);
            if (v.size() != k) return;
            invert(v);
        }
        return;
    }
    int tot = 0;
    for (int i = 1; i + k - 1 <= n; i++)
    {
        while (true)
        {
            int cnt = 0;
            for (int j = i + 1; j <= n; j++) if (f[i][j]) cnt++;
            if (cnt == 0) break;
            int x = cnt % (k - 1), y;
            x = (x == 0 ? 0 : (k - 1 - x + ((k - 1 - x) & 1) * (k - 1)) / 2);
            x = min(x, n - i - cnt);
            x = max(x, k - 1 - cnt);
            y = k - 1 - x;
            vi v{i};
            for (int j = i + 1; j <= n; j++)
            {
                if (!f[i][j] && x-- > 0) v.pb(j);
                else if (f[i][j] && y-- > 0) v.pb(j);
            }
            if (v.size() != k) return;
            if (++tot > p) return;
            solve(v);
        }
    }
}