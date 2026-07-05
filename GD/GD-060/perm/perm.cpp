#include "perm.h"

#include <iostream>
#include <vector>

namespace PERM_DONT_CRUSH_WITH_MY_NAME_I_DONT_WANT_CE
{

using namespace std;

constexpr int MAXN = 30005;

int n;

int zp;
int val[MAXN];

bool vis[MAXN], vp[MAXN];
int nxt[MAXN], pre[MAXN];

int qn(int p)
{
    if (p >= n)
    {
        return p;
    }
    return vp[nxt[p]] ? nxt[p] = qn(nxt[p]) : nxt[p];
}

int qp(int p)
{
    if (p < 0)
    {
        return p;
    }
    return vp[pre[p]] ? pre[p] = qp(pre[p]) : pre[p];
}

}

void init(int c, int t) {
    return;
}

std::vector<int> perm(int _N) {
    using namespace PERM_DONT_CRUSH_WITH_MY_NAME_I_DONT_WANT_CE;
    n = _N;

    for (int i = 0; i < n; i++)
    {
        vis[i] = vp[i] = false;
    }
    val[n - 1] = n;
    zp = 0;
    int zl = 0;
    for (int i = n - 2; ~i; i--)
    {
        val[i] = query(0, i);
        if (!val[i])
        {
            zl = val[i + 1];
            zp = i + 1;
            break;
        }
    }
    for (int i = zp - 1; i; i--)
    {
        val[i] = query(i, n - 1);
    }
    val[0] = n;

    // clog << zp << '\n';
    // for (int i = 0; i < n; i++)
    // {
    //     clog << val[i] << ' ';
    // }
    // clog << '\n';

    vector<int> res(n, n);
    res[zp] = 0;
    vis[0] = vp[zp] = true;
    val[zp] = query(zp, n - 1);
    for (int i = zp - 1; ~i; i--)
    {
        if (val[i] != val[i + 1])
        {
            res[i] = val[i + 1];
            vis[val[i + 1]] = vp[i] = true;
        }
    }
    val[zp] = zl;
    for (int i = zp + 1; i < n; i++)
    {
        if (val[i] != val[i - 1])
        {
            res[i] = val[i - 1];
            vis[val[i - 1]] = vp[i] = true;
        }
    }

    // for (int i = 0; i < n; i++)
    // {
    //     clog << res[i] << ' ';
    // }
    // clog << '\n';

    vector<int> mn = res;
    for (int i = n - 2; i > zp; i--)
    {
        mn[i] = min(mn[i], mn[i + 1]);
    }
    for (int i = 1; i < zp; i++)
    {
        mn[i] = min(mn[i], mn[i - 1]);
    }
    for (int i = 0; i < n; i++)
    {
        pre[i] = i - 1;
        nxt[i] = i + 1;
    }
    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
        {
            int p = qn(zp);
            if (p >= n || mn[p] > i)
            {
                p = qp(zp);
            }
            // cout << i << ' ' << p << '\n';
            res[p] = i;
            vp[p] = true;
        }
    }

    // for (int i = 0; i < n; i++)
    // {
    //     clog << res[i] << ' ';
    // }
    // clog << '\n';

    return res;
}
