#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 505;
int c, t, x, y, n, m, k, p, sum, sl[N];//sum of line[i] = sl[i]
vector<pair<int, int>> e[N];
int d[N][N], dst, mod, pos;

struct SegTree1
{
    int s[4 * N];
    void pushup(int p)
    {
        s[p] = s[p * 2] + s[p * 2 + 1];
        return;
    }
    void build(int p, int l, int r)
    {
        if (l == r)
        {
            s[p] = sl[l];
            return;
        }
        int mid = (l + r) / 2;
        build(p * 2, l, mid);
        build(p * 2 + 1, mid + 1, r);
        pushup(p);
        return;
    }
    void modify(int p, int l, int r)
    {
        if (l == r)
        {
            s[l] = sl[l] = l - 1 - sl[l];
            return;
        }
        int mid = (l + r) / 2;
        modify(p * 2, l, mid);
        modify(p * 2 + 1, mid + 1, r);
        pushup(p);
        return;
    }
}T1;

struct SegTree2
{
    int lvs[4 * N];
    void pushup(int p)
    {
        lvs[p] = lvs[p * 2] + lvs[p * 2 + 1];
        return;
    }
    void build(int p, int l, int r, int x)//line:x
    {
        if (l == r)
        {
            lvs[p] = d[x][l];
            return;
        }
        int mid = (l + r) / 2;
        build(p * 2, l, mid, x);
        build(p * 2 + 1, mid + 1, r, x);
        pushup(p);
        return;
    }
    void modify(int p, int l, int r, int x)//line:x
    {
        if (l == r)
        {
            lvs[l] ^= 1;
            return;
        }
        int mid = (l + r) / 2;
        modify(p * 2, l, mid, x);
        modify(p * 2 + 1, mid + 1, r, x);
        pushup(p);
        return;
    }
}T2[N];

void init(int c, int t)
{
    freopen("starmap.in", "r",stdin);
    freopen("starmap.out", "w",stdout);
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    memset(d, 0, sizeof(d));
    sum = m * 2;
    for (int i = 0; i < m; i++)
    {
        x = u[i], y = v[i];
        d[x][y] |= 1;
        d[y][x] |= 1;
    }
    mod = k * (k - 1) / 2;
    dst = (n * (n - 1) / 2) % mod;
    pos = m % mod;
    if (dst % 2 == pos % 2)
    {
        report(n * (n - 1) / 2);
    }
    else
    {
        if (mod & 1)
        {
            report(n * (n - 1) / 2);
        }
        else
        {
            report(n * (n - 1) / 2 - 1);
        }
    }
    return;
}

void opt(vector<int> s)
{
    //divide into continuous parts
    return;
}
