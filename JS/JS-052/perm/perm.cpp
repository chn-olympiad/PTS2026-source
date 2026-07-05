#include "perm.h"
#include <vector>
#include <set>

using namespace std;

void init(int c, int t)
{
}

std::vector<int> perm(int n)
{
    vector<int> ans(n, -1);

    vector<int> qb(n, -1);
    int i0 = 0;
    for (int i = n - 1; i >= 0; --i)
    {

        if (i == n - 1)
            qb[i] = n;
        else
            qb[i] = query(0, i);
        if (qb[i] == 0)
        {
            i0 = i + 1;
            break;
        }
    }
    ans[i0] = 0;
    for (int i = i0 + 1; i < n; ++i)
    {
        if (qb[i] != qb[i - 1])
        {
            ans[i] = qb[i - 1];
        }
    }

    vector<int> qf(n, -1);
    for (int i = 0; i <= i0; ++i)
    {
        if (i == 0)
            qf[i] = n;
        else
            qf[i] = query(i, n - 1);
    }
    for (int i = 0; i < i0; ++i)
    {
        if (qf[i] != qf[i + 1])
        {
            ans[i] = qf[i + 1];
        }
    }

    // for (auto &&i : ans)
    //     cerr << i << " ";
    // cerr << endl;

    vector<int> pos(n, -1);
    set<int> blank;
    for (int i = 0; i < n; ++i)
    {
        if (ans[i] == -1)
        {
            blank.insert(i);
        }
        else
        {
            pos[ans[i]] = i;
        }
    }

    int l = i0, r = i0;
    for (int i = 1; i < n; ++i)
    {
        if (pos[i] != -1)
        {
            if (pos[i] < l)
            {
                l = pos[i];
            }
            else
            {
                r = pos[i];
            }
        }
        else
        {
            int j = *blank.lower_bound(l);
            ans[j] = i;
            blank.erase(j);
        }
    }

    return ans;
}
