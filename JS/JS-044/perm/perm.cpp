#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t)
{
    return;
}
vector<int> perm(int n)
{
    vector<int> pre(n), suf(n);
    pre[0] = suf[n - 1] = n;
    for (int i=1;i<n;++i)
        if (pre[i - 1]) pre[i] = query(i, n - 1);
        else break;
    for (int i=n-2;i>=0;--i)
        if (suf[i + 1] && !pre[i + 1]) suf[i] = query(0, i);
        else break;
    auto ask = [&](int l, int r)
    {
        return min(pre[l], suf[r]);
    };
    int l = 0, r = n - 1;
    while (l < r)
    {
        int m = (l + r) >> 1;
        if (ask(l, m)) r = m;
        else l = m + 1;
    }
    vector<int> res(n);
    vector<int> stk;
    int now = 1;
    while (now < n)
    {
        if (ask(0, r) > now)
        {
            int x = 0, y = l - 1;
            while (x < y)
            {
                int m = (x + y + 1) >> 1;
                if (ask(m, r) > now) x = m;
                else y = m - 1;
            }
            for (int i=x+1;i<l;++i) stk.emplace_back(i);
            int z = ask(x, r);
            for (int i=now+1;i<z;++i)
            {
                res[stk.back()] = i;
                stk.pop_back();
            }
            res[x] = now;
            now = z;
            l = x;
        }
        else
        {
            int x = r + 1, y = n - 1;
            while (x < y)
            {
                int m = (x + y) >> 1;
                if (ask(l, m) > now) y = m;
                else x = m + 1;
            }
            for (int i=r+1;i<x;++i) stk.emplace_back(i);
            int z = ask(l, x);
            for (int i=now+1;i<z;++i)
            {
                res[stk.back()] = i;
                stk.pop_back();
            }
            res[x] = now;
            now = z;
            r = x;
        }
    }
    return res;
}
