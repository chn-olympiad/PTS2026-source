#include "perm.h"

void init(int c, int t)
{
    return;
}

std::vector<int> perm(int n)
{
    int seq[n], q[n];
    bool st[n];
    bool flag = false;
    int l = -1, r = -1;
    for (int i = 0; i < n; i ++ ) seq[i] = -1, st[i] = false;
    for (int i = 0; i < n; i ++ )
    {
        q[i] = query(0, i);
        if (!flag && q[i]) flag = true, l = r = i, seq[i] = 0;
    }
    st[0] = true;
    int cur = 1;
    while (l != 0 || r != n - 1)
    {
        if (q[r] > cur)
        {
            int pos = l - 1, pre;
            while (pos >= 0)
            {
                pre = query(pos, r);
                if (pre > cur) break;
                pos -- ;
            }
            seq[pos] = cur, st[cur] = true;
            for (int i = pos + 1, j = cur + 1; i < r && j < pre; i ++ )
                if (seq[i] == -1)
                {
                    seq[i] = j, st[j] = true;
                    j ++ ;
                }
            l = pos, cur = pre;
        }
        else
        {
            int pos = r + 1, pre;
            while (pos < n)
            {
                pre = query(l, pos);
                if (pre > cur) break;
                pos ++ ;
            }
            seq[pos] = cur, st[cur] = true;
            for (int i = l + 1, j = cur + 1; i < pos && j < pre; i ++ )
                if (seq[i] == -1)
                {
                    seq[i] = j, st[j] = true;
                    j ++ ;
                }
            r = pos, cur = pre;
        }
    }

    for (int i = 0, j = 0; i < n; i ++ )
        if (seq[i] == -1)
        {
            while (j < n && st[j]) j ++ ;
            seq[i] = j, st[j] = true;
        }

    std::vector<int> ans; ans.clear();
    ans.reserve(n);
    for (int i = 0; i < n; i ++ ) ans.push_back(seq[i]);
    return ans;
}
