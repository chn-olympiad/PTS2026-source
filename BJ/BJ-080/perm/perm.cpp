#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    vector<int> ans(n, -1);
    vector<int> sp;
    int l, r;
    for (int i = 1; i <= n; i++)
    {
        if (i == 1)
        {
            int p = 0, q = n - 1;
            while (p < q)
            {
                int mid = p + q >> 1;
                if (query(0, mid) > 0) q = mid;
                else p = mid + 1;
            }
            l = r = p + 1;
            ans[p] = 0;
            continue;
        }
        if (l > 1 && query(0, r - 1) > i - 1)
        {
            int p = 0, q = l - 2;
            while (p < q)
            {
                int mid = p + q + 1 >> 1;
                if (query(mid, r - 1) > i - 1) p = mid;
                else q = mid - 1;
            }
            for (int j = p + 1; j < l - 1; j++) sp.push_back(j);
            bool flag = 0;
            if (p + 1 == l - 1) flag = 1;
            l = p + 1;
            ans[p] = i - 1;
            if (flag) continue;
            int t = query(l - 1, r - 1);
            while (i < t)
            {
                ans[sp.back()] = i++;
                sp.pop_back();
            }
        }
        else
        {
            int p = r, q = n - 1;
            while (p < q)
            {
                int mid = p + q >> 1;
                if (query(l - 1, mid) > i - 1) q = mid;
                else p = mid + 1;
            }
            for (int j = r; j < p; j++) sp.push_back(j);
            bool flag = 0;
            if (p == r) flag = 1;
            r = p + 1;
            ans[p] = i - 1;
            if (flag) continue;
            int t = query(l - 1, r - 1);
            while (i < t)
            {
                ans[sp.back()] = i++;
                sp.pop_back();
            }
        }
    }
    return ans;
}
