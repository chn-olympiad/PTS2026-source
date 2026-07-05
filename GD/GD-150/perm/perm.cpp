#include "perm.h"
#include <queue>
#include <map>
#include <iostream>
using namespace std;

void init(int c, int t)
{
}

std::vector<int> perm(int n)
{
    vector<int> ans(n, -1);
    queue<int> bin;
    int rangel, ranger;
    int now_ans = 1;

    map<pair<int, int>, int> mp; // 记忆优化
    auto gen = [&](int l, int r)
    {
        if (mp.count({l, r}))
            return mp[{l, r}];
        else
            return mp[{l, r}] = query(l, r);
    };

    {
        // 二分查找0
        int l = 0, r = n - 1;
        while (l < r)
        {
            int mid = (l + r) >> 1;
            if (gen(0, mid) > 0)
                r = mid;
            else
                l = mid + 1;
        }
        rangel = ranger = r;
    }

    ans[rangel] = 0;

    // 用于将剩余一些不重要的数字拍进序列中
    auto put_in = [&](int l, int r)
    {
        for (int i = l; i <= r; i++)
        {
            ans[bin.front()] = i;
            bin.pop();
        }
    };

    int las = 1;
    while (true)
    {
        if (rangel == 0 && ranger == n - 1)
            break;

        // 向两边拓展
        if (gen(0, ranger) > now_ans)
        {
            // 向左拓展
            int l = 0, r = rangel - 1;
            while (l < r)
            {
                int mid = (l + r + 1) >> 1;
                if (gen(mid, ranger) > now_ans)
                    l = mid;
                else
                    r = mid - 1;
            }
            // l的位置上即now_ans对应数字的所在位置
            las = gen(l, ranger);
            ans[l] = now_ans;
            for (int i = l + 1; i < rangel; i++)
                bin.push(i); // 能放的地方
            put_in(now_ans + 1, las - 1);
            rangel = l;
            now_ans = las;
        }
        else
        {
            // 向右拓展
            int l = ranger + 1, r = n - 1;
            while (l < r)
            {
                int mid = (l + r) >> 1;
                if (gen(rangel, mid) > now_ans)
                    r = mid;
                else
                    l = mid + 1;
            }
            las = gen(rangel, r);
            // r的位置上即now_ans对应数字的所在位置
            ans[r] = now_ans;
            for (int i = ranger + 1; i < r; i++)
                bin.push(i); // 能放的地方
            put_in(now_ans + 1, las - 1);
            ranger = r;
            now_ans = las;
        }
    }

    put_in(now_ans, n - 1); // 把剩下的put进去

    return ans;
}
