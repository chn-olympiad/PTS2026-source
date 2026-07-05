#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) 
{
    return;
}

int fa[100009];

int find(int x)
{
    return x == fa[x] ? x : fa[x] = find(fa[x]);
}

int ask(int l, int r)
{
    if (l > r)
        return 0;
    return query(l, r);
}

std::vector<int> perm(int n) 
{
    vector < int > a(n), b(n), L(n), R(n);
    for (int i = 0;i <= n;++ i)
        fa[i] = i;
    a[n - 1] = b[0] = n;
    // for (int i = 0;i < n - 1;++ i)
    //     a[i] = query(0, i);
    // for (int i = 1;i < n;++ i)
    //     b[i] = query(i, n - 1);
    {
        int pos = 0, tmp;
        while (pos < n && (tmp = ask(pos + 1, n - 1)))
            b[++ pos] = tmp;
        for (int i = pos;i < n - 1;++ i)
            a[i] = ask(0, i);
    }
    vector < int > p(n), vis(n), tr(n), tl(n);
    for (int i = 0;i < n;++ i)
        R[i] = tr[i] = n - 1;
    for (int i = 0;i < n;++ i)
    {
        if (a[i])
            tr[a[i] - 1] = min(tr[a[i] - 1], i);
        // for (int j = 0;j < a[i];++ j)
        //     R[j] = min(R[j], i);
        if (i != n - 1)
            L[a[i]] = max(L[a[i]], i + 1);
    }
    for (int i = 0;i < n;++ i)
    {
        if (b[i])
            tl[b[i] - 1] = max(tl[b[i] - 1], i);
        // for (int j = 0;j < b[i];++ j)
        //     L[j] = max(L[j], i);
        if (i)
            R[b[i]] = min(R[b[i]], i - 1);
    }
    for (int i = n - 2;i >= 0;-- i)
        tr[i] = min(tr[i], tr[i + 1]), tl[i] = max(tl[i], tl[i + 1]);
    for (int i = 0;i < n;++ i)
        L[i] = max(L[i], tl[i]), R[i] = min(R[i], tr[i]);
    vector < int > ar;
    for (int i = 0;i < n;++ i)
        if (L[i] == R[i])
            fa[L[i]] = L[i] + 1, p[L[i]] = i;
        else
            ar.push_back(i);
    sort(ar.begin(), ar.end(), [&](int x, int y){return R[x] - L[x] + 1 < R[y] - L[y] + 1;});
    for (int i : ar)
    {
        int cur = find(L[i]);
        p[cur] = i, fa[cur] = cur + 1;
    }
    return p;
}
