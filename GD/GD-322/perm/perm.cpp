#include "perm.h"
#include <algorithm>
int bl, A;
void init(int c, int t)
{
    if (c <= 3)
        bl = 1;
    else if (c == 9 || c == 10)
        A = 1;
}
std::vector<int> perm(int n)
{
    if (bl)
    {
        std::vector<int> ans(n), pre(n), suf(n);
        for (int i = 0; i < n; ++i)
            pre[i] = query(0, i), suf[i] = query(i, n - 1), ans[i] = i;
        do
        {
            std::vector<int> vis(n);
            int mex = 0, flag = 1;
            for (int i = 0; i < n; ++i)
            {
                vis[ans[i]] = 1;
                while (mex < n && vis[mex])
                    ++mex;
                if (mex == pre[i])
                    continue;
                flag = 0;
                break;
            }
            if (!flag)
                continue;
            for (auto &i : vis)
                i = 0;
            mex = 0;
            for (int i = n - 1; i >= 0; --i)
            {
                vis[ans[i]] = 1;
                while (mex < n && vis[mex])
                    ++mex;
                if (mex == suf[i])
                    continue;
                flag = 0;
                break;
            }
            if (!flag)
                continue;
            return ans;
        } while (std::next_permutation(ans.begin(), ans.end()));
    }
    else if (A)
    {
        std::vector<int> ans(n, -1), vis(n), pre(n);
        for (int i = 0; i < n; ++i)
            pre[i] = query(0, i);
        int lst = n;
        for (int i = n - 2; i >= 0; --i)
        {
            if (pre[i] == lst)
                continue;
            vis[lst = ans[i + 1] = pre[i]] = 1;
        }
        if (lst)
            vis[ans[0] = 0] = 1;
        std::vector<int> p;
        for (int i = n - 1; i >= 0; --i)
            if (!vis[i])
                p.emplace_back(i);
        for (auto &i : ans)
        {
            if (~i)
                continue;
            i = p.back();
            p.pop_back();
        }
        return ans;
    }
    std::vector<int> ans(n, -1), vis(n), pre(n), suf(n);
    for (int i = 0; i < n; ++i)
        pre[i] = query(0, i), suf[i] = query(i, n - 1);
    int lst = n;
    for (int i = n - 2; i >= 0; --i)
    {
        if (pre[i] == lst)
            continue;
        vis[lst = ans[i + 1] = pre[i]] = 1;
    }
    if (lst)
        vis[ans[0] = 0] = 1;
    lst = n;
    for (int i = 1; i < n; ++i)
    {
        if (suf[i] == lst)
            continue;
        vis[lst = ans[i - 1] = suf[i]] = 1;
    }
    if (lst)
        vis[ans[n - 1] = 0] = 1;
    std::vector<int> p;
    for (int i = n - 1; i >= 0; --i)
        if (!vis[i])
            p.emplace_back(i);
    for (auto &i : ans)
    {
        if (~i)
            continue;
        i = p.back();
        p.pop_back();
    }
    return ans;
}
/*
0 10
6
5 4 1 0 2 3
8
5 7 6 1 2 0 4 3
10
5 1 0 2 3 6 8 9 7 4
10
8 5 4 1 2 6 3 0 9 7
10
8 6 2 4 9 7 5 1 3 0
10
5 2 6 8 0 3 1 4 7 9
10
5 4 1 0 2 6 8 3 9 7
10
5 2 3 6 0 1 4 7 9 8
10
3 0 2 1 5 4 6 8 7 9
10
2 3 1 5 0 6 4 7 8 9

*/