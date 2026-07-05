// #include <bits/stdc++.h>
// #include <vector>
#include "perm.h"
#include <bitset>
#include <set>
// #include <iostream>

using namespace std;

void init(int c, int t)
{
    return;
}

std::vector<int> perm(int n)
{
    // query(0, 3);
    // query(3, 4);
    // query(1, 5);
    // query(3, 5);
    // return std::vector<int>{4, 2, 5, 3, 0, 1};

    // return std::vector<int>{4, 1, 5, 3, 0, 2};
    set<int> st;
    for (int i = 0; i < n; i++)
        st.insert(i);
    vector<int> res(n, -1);

    res[0] = query(1, n - 1);
    res[n - 1] = query(0, n - 2);
    st.erase(res[0]), st.erase(res[n - 1]);
    if (n <= 2)
        return res;
    int l = 1, r = n - 2;

    // 哪边大，缩哪边
    // 分类讨论易得正确性
    while (l < r)
    {
        // shrink range [l, r]
        if (res[l - 1] > res[r + 1])
        {
            int i = l + 1;
            int x = query(i, r + 1);
            while (x == res[l - 1])
            {
                res[i - 1] = *st.lower_bound(res[l - 1]);
                st.erase(res[i - 1]);
                i++;
                if (i > r + 1)
                    break;
                x = query(i, r + 1);
            }
            if (x != res[l - 1])
            {
                res[i - 1] = x;
                st.erase(x);
            }
            l = i;
        }
        else
        {
            int i = r - 1;
            int x = query(l - 1, i);
            while (x == res[r + 1])
            {
                res[i + 1] = *st.lower_bound(res[r + 1]);
                st.erase(res[i + 1]);
                i--;
                if (i < l - 1)
                    break;
                x = query(l - 1, i);
            }
            if (x != res[r + 1])
            {
                res[i + 1] = x;
                st.erase(x);
            }
            r = i;
        }
    }
    if (l == r and res[l] == -1)
    {
        // cout << "YYYYYY\n";
        res[l] = *st.begin();
        st.erase(st.begin());
    }
    // cout << l << " " << r << "\n";
    // cout << "res = :\n";
    // for (auto i : res)
    //     cout << i << " ";
    // cout << "\n";
    // if (!st.empty())
    //     cout << "CCCCCCCCCC\n";
    return res;
}