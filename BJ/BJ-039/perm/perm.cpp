#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int cc, tt, n;
void init(int c, int t)
{
    cc = c, tt = t;
}
// query(l, r)
vector <int> a;
bool vis[30005];
int mem[105][105];
inline int qry(int l, int r)
{
    if (cc <= 8)
    {
        if (mem[l][r] != -1)
            return mem[l][r];
        return mem[l][r] = query(l, r);
    }
    return query(l, r);
}
inline int fd(int n)
{
    int l = 0, r = n - 1;
    while (l < r)
    {
        int mid = ((l + r) >> 1);
        if (qry(l, mid))
        {
            r = mid;
        }
        else
            l = mid + 1;
    }
    return l;
}
vector <int> perm(int n)
{
    int cur = 1, l, r;
    a.resize(n);
    for (int i = 0; i < n; i++)
        a[i] = -1, vis[i] = 0;
    if (cc <= 8)
    {
        for (int i = 0; i < 100; i++)
        {
            for (int j = 0; j < 100; j++)
            {
                mem[i][j] = -1;
            }
        }
    }
    if (cc == 9 || cc == 10)
    {
        a[0] = 0;
        for (int i = 1; i < n; i++)
        {
            int x = qry(0, i);
            if (x > cur)
            {
                a[i] = cur;
                vis[a[i]] = 1;
                cur = x;
            }
        }
        int cnt = 1;
        for (int i = 1; i < n; i++)
        {
            while (vis[cnt] && cnt < n)
                cnt++;
            if (a[i] == -1)
                a[i] = cnt, cnt++;
        }
        return a;
    }
    if (cc == 11 || cc == 12)
    {
        l = fd(n);
        r = l, a[l] = 0;
        for (int i = 1; i < n; i++)
        {
            if (l == 0)
            {
                a[r + 1] = i;
                r++;
                continue;
            }
            if (r == n - 1)
            {
                a[l - 1] = i;
                l--;
                continue;
            }
            int x = query(l - 1, r);
            if (x > i)
            {
                a[l - 1] = i;
                l--;
            }
            else
            {
                a[r + 1] = i;
                r++;
            }
        }
        return a;
    }
    l = fd(n);
    r = l, a[l] = 0;
    for (int i = 1; i < n; i++)
    {
        // cerr << i << "[" << l << " " << r << "]" << endl;
        if (cur == i)
        {
            bool b = 0;
            for (int j = l - 1; j >= 0; j--)
            {
                int x = qry(j, r);
                if (x > i)
                {
                    cur = x;
                    l = j;
                    b = 1;
                    a[j] = i;
                    break;
                }
            }
            if (!b)
            {
                for (int j = r + 1; j < n; j++)
                {
                    int x = qry(l, j);
                    if (x > i)
                    {
                        cur = x;
                        r = j;
                        b = 1;
                        a[j] = i;
                        break;
                    }
                }
            }
        }
        else
        {
            for (int j = l; j <= r; j++)
            {
                if (a[j] == -1)
                {
                    a[j] = i;
                    break;
                }
            }
        }
    // for (int i : a)
    // {
    //     cerr << i << " ";
    // }
    // cerr << endl;

    }
    return a;
}