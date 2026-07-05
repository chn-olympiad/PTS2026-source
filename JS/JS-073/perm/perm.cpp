#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t)
{
    return;
}

std::vector<int> perm(int n)
{
    std::vector <std::pair <int, int> > abv;
    int ans[n];
    bool usd[n];
    memset(usd, 0, sizeof usd);
    memset(ans, -1, sizeof ans);
    int p, cu = n, q;
    for (int i = 1; i < n; i++)
    {
        q = query(i, n - 1);
        if (! q)
        {
            usd[0] = 1;
            ans[i - 1] = 0;
            p = i - 1;
            break;
        }
        if (q < cu)
            usd[q] = 1,
            ans[i - 1] = q,
            cu = q;
        else
            abv.push_back(std::make_pair(cu, i - 1));
    }
    cu = n;
    for (int i = n - 2; i >= p; i--)
    {
        q = query(0, i);
        if (q < cu)
            usd[q] = 1,
            ans[i + 1] = q,
            cu = q;
        else
            abv.push_back(std::make_pair(cu, i + 1));
    }
    std::stack <int> s;
    for (int i = 1; i < n; i++)
        if (! usd[i])
            s.push(i);
    std::sort(abv.begin(), abv.end());
    for (int i = abv.size() - 1; i >= 0; i--)
        ans[abv[i].second] = s.top(),
        s.pop();
    std::vector <int> v;
    for (int i = 0; i < n; i++)
        v.push_back(ans[i]);
    return v;
}
