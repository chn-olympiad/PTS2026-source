#include <bits/stdc++.h>
#include "perm.h"
#define vi vector<int>
#define pb push_back
using namespace std;
void init(int c, int t)
{

    return;
}
int ask(int l, int r)
{
    return query(l - 1, r - 1);
}
int w[30010], ans[30010], p[30010];
vi perm(int n)
{
    for (int i = 1; i <= n; i++) w[i] = ans[i] = p[i] = -1;
    w[n] = n;
    int pos = n;
    while (pos > 1 && (w[pos - 1] = ask(1, pos - 1))) pos--;
    ans[pos] = 0;
    for (int i = pos + 1; i <= n; i++)
    {
        if (w[i] != w[i - 1]) ans[i] = w[i - 1], p[ans[i]] = i;
    }
    w[pos] = ask(pos, n);
    for (int i = pos - 1; i >= 1; i--)
    {
        w[i] = (i == 1 ? n : ask(i, n));
        if (w[i] != w[i + 1]) ans[i] = w[i + 1], p[ans[i]] = i;
    }
    int l = pos, r = pos;
    vi vec;
    for (int i = 1; i < n; i++)
    {
        if (p[i] != -1)
        {
            if (p[i] < l)
            {
                for (int j = l - 1; j > p[i]; j--) vec.pb(j);
                l = p[i];
            }
            else
            {
                for (int j = r + 1; j < p[i]; j++) vec.pb(j);
                r = p[i];
            }
        }
        else
        {
            ans[vec.back()] = i;
            vec.pop_back();
        }
    }
    vi q(n);
    for (int i = 0; i < n; i++) q[i] = ans[i + 1];
    return q;
}