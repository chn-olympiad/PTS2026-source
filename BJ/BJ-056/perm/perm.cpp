#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

typedef vector<int> vi;
const int maxn = 3e4 + 5;

void init(int c, int t) {}

int p[maxn], stk[maxn], tp;
bool vis[maxn];
vi vec[maxn];

vi perm(int n)
{
    int lst = n, i; tp = 0;
    for (i = 0; i < n; i++) p[i] = -1, vis[i] = 0, vec[i].clear();
    for (i = 0; i + 1 < n; i++)
    {
        int x = query(i + 1, n - 1);
        if (x < lst) p[i] = x, lst = x;
        else vec[lst].emplace_back(i);
        if (!x) break;
    }

    lst = n;
    for (int j = n - 1; j > i; j--)
    {
        int x = query(0, j - 1);
        if (x < lst) p[j] = x, lst = x;
        else vec[lst].emplace_back(j);
    }

    for (i = 0; i < n; i++) if (~p[i]) vis[p[i]] = 1;
    for (i = 0; i < n; i++)
    {
        if (vec[i].size()) for (int x : vec[i]) stk[++tp] = x;
        if (!vis[i]) p[stk[tp]] = i, tp--;
    }

    vector<int> res; res.resize(n);
    for (int i = 0; i < n; i++) res[i] = p[i];
    return res;
}