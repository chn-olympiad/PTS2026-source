#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e4 + 5;
int n, c, t, x, px, py, pz, l[N], minx, minx_l, minx_r, maxx, lmaxx;
vector<int> re;
bool st[N];
void init(int c, int t)
{
    freopen("perm.in", "r",stdin);
    freopen("perm.out", "w", stdout);
    return;
}
vector<int> perm(int n)
{
    re.clear();
    memset(l, 0, sizeof(l));
    memset(st, 0, sizeof(st));
    for (int i = 0; i < n; i++)
    {
        x = query(i, i);
        if (x > 0) // h[i] = 0
        {
            px = i;
            break;
        }
    }
    st[0] = 1;
    l[0] = query(1, n - 1);
    l[n - 1] = query(0, n - 2);
    st[l[0]] = 1, st[l[n - 1]] = 1;
    minx = l[0];
    int j = 2;
    while (j <= n - 1)
    {
        x = query(j, n - 1);
        if (x == minx)
        {
            py = j - 2;
            break;
        }
        l[j - 1] = x;
        st[x] = 1;
        j++;
        minx = x;
    }
    minx_l = minx;
    minx = l[n - 1];
    j = n - 3;
    while (j >= 0)
    {
        x = query(0, j);
        if (x == minx)
        {
            pz = j + 2;
            break;
        }
        l[j + 1] = x;
        st[x] = 1;
        j--;
        minx = x;
    }
    minx_r = minx;
    if (py == pz)
    {
        for (int i = 0; i < n; i++)
            re.push_back(l[i]);
        return re;
    }
    for (int i = py + 3; i <= px; i++)
    {
        x = query(i, n - 1);
        if (x == minx_l) continue;
        l[i - 1] = x;
        st[x] = 1;
        minx_l = x;
    }
    for (int i = pz - 3; i >= px; i--)
    {
        x = query(0, i);
        if (x == minx_r) continue;
        l[i + 1] = x;
        st[x] = 1;
        minx_r = x;
    }
    maxx = 0, lmaxx = -1;
    for (int i = 0; i < n; i++)
    {
        if (!st[i])
        {
            if (i > maxx)
            {
                maxx = i;
                if (lmaxx > 0)
                    st[lmaxx] = 0;
                lmaxx = maxx;
                st[i] = 1;
            }
            else if (i > lmaxx)
            {
                if (lmaxx > 0) st[lmaxx] = 0;
                lmaxx = i, st[i] = 1;
            }
        }
    }
    if (l[py] < l[pz])
    {
        l[py + 1] = lmaxx;
        l[pz - 1] = maxx;
    }
    else
    {
        l[py + 1] = maxx;
        l[pz - 1] = lmaxx;
    }
    queue<int> q;
    for (int i = 0; i < n; i++)
        if (!st[i])
            q.push(i);
    for (int i = 0; i < n; i++)
    {
        if ((l[i] == 0 && i != px) && !q.empty())
        {
            l[i] = q.front();
            q.pop();
        }
    }
    for (int i = 0; i < n; i++)
        re.push_back(l[i]);
    return re;
}
