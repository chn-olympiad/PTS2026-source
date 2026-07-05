#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

#define min(x, y) ((x) < (y) ? (x) : (y))
#define max(x, y) ((x) > (y) ? (x) : (y))

namespace
{
    int c;
    map<pair<int, int>, int> mp;
    vector<int> nxt;
    int ask(int l, int r)
    {
        if (l > r)
        {
            swap(l, r);
        }
        if (mp.count({l, r}))
        {
            return mp[{l, r}];
        }
        return mp[{l, r}] = query(l, r);
    }
    int find(int i)
    {
        return nxt[i] == i ? i : nxt[i] = find(nxt[i]);
    }
    struct seg1 // range checkmin
    {
#define ls (u << 1)
#define rs (ls | 1)
        struct nde
        {
            int mx, se, tg;
        };
        vector<nde> t;
        seg1(int n)
        {
            t.assign(4 * n + 5, {n - 1, -1, -1});
        }
        void pushup(int u)
        {
            if (t[ls].se >= t[rs].mx)
            {
                t[u].mx = t[ls].mx;
                t[u].se = t[ls].se;
            }
            else if (t[rs].se >= t[ls].mx)
            {
                t[u].mx = t[rs].mx;
                t[u].se = t[rs].se;
            }
            else if (t[ls].mx != t[rs].mx)
            {
                t[u].mx = max(t[ls].mx, t[rs].mx);
                t[u].se = min(t[ls].mx, t[rs].mx);
            }
            else
            {
                t[u].mx = t[ls].mx;
                t[u].se = max(t[ls].se, t[rs].se);
            }
        }
        void down(int u, int v)
        {
            t[u].mx = min(t[u].mx, v);
            if (~t[u].tg)
            {
                t[u].tg = min(t[u].tg, v);
            }
            else
            {
                t[u].tg = v;
            }
        }
        void pushdown(int u)
        {
            if (~t[u].tg)
            {
                down(ls, t[u].tg);
                down(rs, t[u].tg);
                t[u].tg = -1;
            }
        }
        void dfs(int u, int l, int r, int v)
        {
            if (l == r)
            {
                t[u].mx = min(t[u].mx, v);
                return;
            }
            else if (v >= t[u].mx)
            {
                return;
            }
            else if (v > t[u].se)
            {
                return down(u, v);
            }
            else
            {
                int mid = (l + r) >> 1;
                dfs(ls, l, mid, v);
                dfs(rs, mid + 1, r, v);
                return;
            }
        }
        void update(int u, int l, int r, int ql, int qr, int v)
        {
            if (ql > qr)
            {
                return;
            }
            if (ql <= l && r <= qr)
            {
                return dfs(u, l, r, v);
            }
            int mid = (l + r) >> 1;
            pushdown(u);
            if (ql <= mid)
            {
                update(ls, l, mid, ql, qr, v);
            }
            if (mid < qr)
            {
                update(rs, mid + 1, r, ql, qr, v);
            }
            pushup(u);
        }
        int get(int u, int l, int r, int x)
        {
            if (l == r)
            {
                return t[u].mx;
            }
            pushdown(u);
            int mid = (l + r) >> 1;
            if (x <= mid)
            {
                return get(ls, l, mid, x);
            }
            else
            {
                return get(rs, mid + 1, r, x);
            }
        }
#undef ls
#undef rs
    };
    struct seg2 // range checkmax
    {
#define ls (u << 1)
#define rs (ls | 1)
        struct nde
        {
            int mn, se, tg;
        };
        vector<nde> t;
        seg2(int n)
        {
            t.assign(4 * n + 5, {0, -1, -1});
        }
        int tmp[4];
        void pushup(int u)
        {
            if (t[ls].se <= t[rs].mn)
            {
                t[u].mn = t[ls].mn;
                t[u].se = t[ls].se;
            }
            else if (t[rs].se <= t[ls].mn)
            {
                t[u].mn = t[rs].mn;
                t[u].se = t[rs].se;
            }
            else if (t[ls].mn != t[rs].mn)
            {
                t[u].mn = min(t[ls].mn, t[rs].mn);
                t[u].se = max(t[ls].mn, t[rs].mn);
            }
            else
            {
                t[u].mn = t[ls].mn;
                t[u].se = min(t[ls].se, t[rs].se);
            }
        }
        void down(int u, int v)
        {
            t[u].mn = min(t[u].mn, v);
            if (~t[u].tg)
            {
                t[u].tg = min(t[u].tg, v);
            }
            else
            {
                t[u].tg = v;
            }
        }
        void pushdown(int u)
        {
            if (~t[u].tg)
            {
                down(ls, t[u].tg);
                down(rs, t[u].tg);
                t[u].tg = -1;
            }
        }
        void dfs(int u, int l, int r, int v)
        {
            if (l == r)
            {
                t[u].mn = max(t[u].mn, v);
                return;
            }
            else if (v <= t[u].mn)
            {
                return;
            }
            else if (v < t[u].se)
            {
                return down(u, v);
            }
            else
            {
                int mid = (l + r) >> 1;
                dfs(ls, l, mid, v);
                dfs(rs, mid + 1, r, v);
                return;
            }
        }
        void update(int u, int l, int r, int ql, int qr, int v)
        {
            if (ql > qr)
            {
                return;
            }
            if (ql <= l && r <= qr)
            {
                return dfs(u, l, r, v);
            }
            int mid = (l + r) >> 1;
            pushdown(u);
            if (ql <= mid)
            {
                update(ls, l, mid, ql, qr, v);
            }
            if (mid < qr)
            {
                update(rs, mid + 1, r, ql, qr, v);
            }
            pushup(u);
        }
        int get(int u, int l, int r, int x)
        {
            if (l == r)
            {
                return t[u].mn;
            }
            pushdown(u);
            int mid = (l + r) >> 1;
            if (x <= mid)
            {
                return get(ls, l, mid, x);
            }
            else
            {
                return get(rs, mid + 1, r, x);
            }
        }
#undef ls
#undef rs
    };
}
void init(int c, int)
{
    ::c = c;
    return;
}
std::vector<int> perm(int n)
{
    if (n == 1)
    {
        return {0};
    }
    mp.clear();

    int p0 = -1;

    seg2 l(n);
    l.update(1, 0, n - 1, 0, 0, p0);

    seg1 r(n);
    r.update(1, 0, n - 1, 0, 0, p0);

    vector<int> a(n), res(n, -1);
    for (int i = n - 1; ~i; --i)
    {
        if (i < p0)
        {
            a[i] = ask(i, n - 1);
            l.update(1, 0, n - 1, 1, a[i] - 1, i);
        }
        else if (i > p0)
        {
            a[i] = ask(i, 0);
            if (!a[i])
            {
                p0 = ++i;
                continue;
            }
            r.update(1, 0, n - 1, 1, a[i] - 1, i);
        }
    }
    // cerr << p0 << '\n';
    if (!~p0)
    {
        p0 = 0;
    }
    res[p0] = 0;

    nxt.resize(n + 1);
    iota(nxt.begin(), nxt.end(), 0);

    a[p0] = ask(p0, n - 1);
    l.update(1, 0, n - 1, 1, a[p0] - 1, p0);
    for (int i = p0 - 1; ~i; --i)
    {
        if (a[i] != a[i + 1])
        {
            res[i] = a[i + 1];
            l.update(1, 0, n - 1, res[i], res[i], i);
            r.update(1, 0, n - 1, res[i], res[i], i);
            l.update(1, 0, n - 1, a[i + 1] + 1, a[i] - 1, i + 1);
        }
    }
    a[p0] = ask(0, p0);
    r.update(1, 0, n - 1, 1, a[p0] - 1, p0);
    for (int i = p0 + 1; i < n; ++i)
    {
        if (a[i] != a[i - 1])
        {
            res[i] = a[i - 1];
            l.update(1, 0, n - 1, res[i], res[i], i);
            r.update(1, 0, n - 1, res[i], res[i], i);
            r.update(1, 0, n - 1, a[i - 1] + 1, a[i] - 1, i - 1);
        }
    }
    vector<pair<int, int>> wait;
    for (int i = 0; i < n; ++i)
    {
        int li = l.get(1, 0, n - 1, i);
        int ri = r.get(1, 0, n - 1, i);
        if (li < ri)
        {
            wait.push_back({ri - li, i});
        }
        else
        {
            res[li] = i;
            nxt[li] = nxt[li] + 1;
        }
    }
    sort(wait.begin(), wait.end());
    for (auto &g : wait)
    {
        int i = g.second;
        int li = l.get(1, 0, n - 1, i);
        int ri = r.get(1, 0, n - 1, i);
        for (int j = li; j <= ri; ++j)
        {
            j = find(j);
            if (!~res[j])
            {
                res[j] = i;
                nxt[j] = nxt[j] + 1;
                break;
            }
        }
    }
    // for (int i = 0; i < n; ++i)
    // {
    //     cerr << res[i] << " \n"[i == n - 1];
    // }
    return res;
}
