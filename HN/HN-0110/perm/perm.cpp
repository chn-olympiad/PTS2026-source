#include <bits/stdc++.h>
#include "perm.h"
using i64 = long long;
using ui64 = unsigned long long;
using namespace std;
const int N = 3e4 + 5;
int ans[N], cnt;
bool vis[N];
void init (int c, int t)
{
}
vector <int> perm (int n)
{
    cnt = 0;
    for (int i = 0; i < N; ++ i)
        vis[i] = 0,
        ans[i] = -1;
    int j, k, pre = -1;
    for (j = 0; j < n - 1; ++ j)
    {
        int tmp = query (j + 1, n - 1);
        if (tmp == pre)
        {
            -- j;
            break;
        }
        ++ cnt;
        ans[j] = tmp;
        vis[tmp] = 1;
        pre = tmp;
    }
    pre = -1;
    for (k = n - 1; k > j; -- k)
    {
        if (cnt == n - 1)
        {
            for (int fk = 0; fk < n; ++ fk)
                if (! vis[fk])
                    ans[k] = fk;
            break;
        }
        int tmp = query (0, k - 1);
        if (tmp == pre)
        {
            ++ k;
            break;
        }
        ++ cnt;
        ans[k] = tmp;
        vis[tmp] = 1;
        pre = tmp;
    }
    if (j < k - 1)
    {
        if (ans[j] == 0)
        {
            int pre = query (0, j), st[N], r = 0, l = 1;
            for (int i = j + 1; i < k; ++ i)
            {
                int tmp = query (0, i);
                if (pre ^ tmp)
                    vis[pre] = 1,
                    ans[i] = pre,
                    pre = tmp;
                else
                    st[++ r] = i;
            }
            for (int i = 0; i < n; ++ i)
                if (! vis[i])
                    ans[st[l ++]] = i;
        }
        else if (ans[k] == 0)
        {
            int pre = query (k, n - 1), st[N], r = 0, l = 1;
            for (int i = k - 1; i > j; -- i)
            {
                int tmp = query (i, n - 1);
                if (pre ^ tmp)
                    vis[pre] = 1,
                    ans[i] = pre,
                    pre = tmp;
                else
                    st[++ r] = i;
            }
            for (int i = 0; i < n; ++ i)
                if (! vis[i])
                    ans[st[l ++]] = i;
        }
        else
        {
            int l = j + 1, r = k - 1;
            while (l < r)
            {
                int mid = ((l + r) >> 1);
                if (query (l, mid) > 0)
                    r = mid;
                else
                    l = mid + 1;
            }
            ans[l] = 0;
            int pre = query (l, n - 1), st1[N], tl1 = 0, tp1 = 1, st2[N], tl2 = 0, tp2 = 1;
            for (int i = l - 1; i > j; -- i)
            {
                int tmp = query (i, n - 1);
                if (pre ^ tmp)
                    vis[pre] = 1,
                    ans[i] = pre,
                    pre = tmp;
                else
                    st1[++ tl1] = i;
            }
            pre = query (0, l);
            for (int i = l + 1; i < k; ++ i)
            {
                int tmp = query (0, i);
                if (pre ^ tmp)
                    vis[pre] = 1,
                    ans[i] = pre,
                    pre = tmp;
                else
                    st1[++ tl1] = i;
            }
            for (int i = 1; i < n; ++ i)
                if (! vis[i])
                    ans[st1[tp1 ++]] = i;
        }
    }
    vector <int> dk;
    dk.clear ();
    for (int i = 0; i < n; ++ i)
        dk.push_back (ans[i]);
    return dk;
}