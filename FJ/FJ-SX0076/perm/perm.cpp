#include <map>
#include <set>
#include "perm.h"
typedef std::pair<int, int> PII;
void init(int c, int t)
{
    return;
}
struct SUB1
{
    int st[15], chk[15], ans[15][15];
    bool dfs(std::vector<int> &res, int u, int &n)
    {
        if (u == n - 1)
        {
            for (int i = 0; i < n; i ++)
            {
                for (int j = 0; j < n; j ++)chk[j] = 0;
                for (int j = i, mex = 0; j < n; j ++)
                {
                    chk[res[j]] = 1;
                    while (chk[mex])mex ++;
                    if (mex != ans[i][j])return 0;
                }
            }
            return 1;
        }
        for (int i = 0; i < n; i ++)
        {
            if (!st[i])
            {
                st[i] = 1;
                res[u] = i;
                if (dfs(res, u + 1, n))return 1;
                res[u] = 0;
                st[i] = 0;
            }
        }
        return 0;
    }
    std::vector<int> get(int n)
    {
        std::vector<int> res;
        res.resize(n);
        for (int i = 0; i < n; i ++)st[i] = 0;
        for (int i = 0; i < n; i ++)
        {
            for (int j = i; j < n; j ++)ans[i][j] = query(i, j);
        }
        res[0] = query(1, n - 1);
        res[n - 1] = query(0, n - 2);
        st[res[0]] = st[res[n - 1]] = 1;
        dfs(res, 1, n);
        return res;
    }
}S1;
struct SUB2
{
    std::map<PII, int> QA;
    int Q(int l, int r)
    {
        if (l > r)return -1;
        if (QA.count({l, r}))return QA[{l, r}];
        return QA[{l, r}] = query(l, r);
    }
    int gt0(int l, int r)
    {
        while (l < r)
        {
            int mid = l + r >> 1;
            if (Q(0, mid))r = mid;
            else l = mid + 1;
        }
        return l;
    }
    int find_left(int l, int r, int &L, int R, int c)
    {
        int lastans = -1;
        while (l < r)
        {
            int mid = l + r + 1 >> 1;
            if ((lastans = Q(mid, R)) > c)l = mid;
            else r = mid - 1;
        }
        lastans = query(l, R);
        if (lastans > c)L = l;
        return lastans;
    }
    int find_right(int l, int r, int L, int &R, int c)
    {
        int lastans = -1;
        while (l < r)
        {
            int mid = l + r >> 1;
            if ((lastans = Q(L, mid)) > c)r = mid;
            else l = mid + 1;
        }
        lastans = query(L, l);
        if (lastans > c)R = l;
        return lastans;
    }
    std::vector<int> get(int n)
    {
        QA.clear();
        std::vector<int> res;
        std::set<int> S;
        res.resize(n);
        for (int i = 0; i < n; i ++)
        {
            res[i] = -1;
            S.insert(i);
        }
        int l = 0, r = 0;
        res[l = r = gt0(0, n - 1)] = 0;
        S.erase(l);
        int cur = 1;
        while (cur < n)
        {
            int t = std::max(find_left(0, l, l, r, cur), find_right(r, n - 1, l, r, cur));
            if (S.find(l) != S.end())
            {
                res[l] = cur ++;
                S.erase(l);
            }
            if (S.find(r) != S.end())
            {
                res[r] = cur ++;
                S.erase(r);
            }
            while (cur < t)
            {
                auto it = S.lower_bound(l);
                if (it != S.end() && *it <= r)
                {
                    res[*it] = cur ++;
                    S.erase(it);
                }
            }
        }
        return res;
    }
}S2;
std::vector<int> perm(int n)
{
    if (n <= 10)return S1.get(n);
    else return S2.get(n);
}
