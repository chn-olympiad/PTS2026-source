#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    std::vector<int> res(n, -1);
    int nl = 0, nr = n - 1; // 必须包含的区间
    while (nl < nr)
    {
        int mid = (nl + nr) >> 1;
        if (query(nl, mid) > 0)
        {
            nr = mid;
        }
        else
        {
            nl = mid + 1;
        }
    } // 初始为 0 所在的点
    res[nr] = 0;
    for (int i = 1; i < n; i++)
    {
        if (query(nl, nr) > i)
        {
            for (int j = nl; j <= nr; j++)
            {
                if (res[j] == -1)
                {
                    res[j] = i;
                    break;
                }
            }
        }
        else if (query(0, nr) > i)
        {
            int l = 0, r = nl - 1;
            while (l < r)
            {
                int mid = (l + r + 1) >> 1;
                if (query(mid, nr) > i)
                {
                    l = mid;
                } // 有可能在这个点
                else
                {
                    r = mid - 1;
                } // 没有可能
            }
            res[l] = i;
            nl = min(nl, l);
            nr = max(nr, l);
        }
        else // 肯定在 nr 右边
        {
            int l = nr + 1, r = n - 1;
            while (l < r)
            {
                int mid = (l + r) >> 1;
                if (query(nl, mid) > i)
                {
                    r = mid;
                }
                else
                {
                    l = mid + 1;
                }
            }
            res[r] = i;
            nl = min(nl, r);
            nr = max(nr, r);
        }
    }
    return res;
}
/*
神秘 mex 二分题
样例过了就得了，谁知道 CCF 爷他听得见听不见啊？

<2h 秒了
秒在哪？
秒在我一秒想出100个 mex 的用法。
依旧爱 mex tv。
我在忍住不要 mex 挑战中获得了 0 秒的好成绩，你也来试试吧！
*/