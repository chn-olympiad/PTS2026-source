#include <bits/stdc++.h>
#include "perm.h"

const int N = 3e4 + 5;
int n, cl, cr;

struct Range
{
    int l, r;
    Range operator&(const Range& mem) const
    {
        return {std::max(l, mem.l), std::min(r, mem.r)};
    }
    Range& operator&=(const Range& mem)
    {
        l = std::max(l, mem.l);
        r = std::min(r, mem.r);
        return *this;
    }
};

int root;
class SegmentTree
{
#define lson (x << 1)
#define rson (lson | 1)
    Range c[N << 2];
public:
    SegmentTree()
    {
        root = 1;
    }
    void build(int x = root, int l = 0, int r = n)
    {
        c[x] = {1, n};
        if (l == r) return;
        int mid = (l + r) >> 1;
        build(lson, l, mid);
        build(rson, mid + 1, r);
    }
    void update(int st, int ed, Range ran, int x = root, int l = 0, int r = n)
    {
        if (st <= l && r <= ed)
        {
            c[x] &= ran;
            return;
        }
        int mid = (l + r) >> 1;
        if (st <= mid)
            update(st, ed, ran, lson, l, mid);
        if (mid < ed)
            update(st, ed, ran, rson, mid + 1, r);
    }
    Range query(int pos, int x = root, int l = 0, int r = n)
    {
        if (l == r) return c[x];
        int mid = (l + r) >> 1;
        Range res = c[x];
        if (pos <= mid) res &= query(pos, lson, l, mid);
        else res &= query(pos, rson, mid + 1, r);
        return res;
    }
} obj;


std::vector<int> ans;
std::map<int, int> cach[N];

void init(int c, int t)
{
}

int linquery(int l, int r)
{
    if (cach[l].find(r) == cach[l].end())
    {
        cach[l][r] = query(l - 1, r - 1);
        if (cach[l][r])
            obj.update(0, cach[l][r] - 1, {l, r});
    }
    return cach[l][r];
}

std::pair<int, int> findpos(int cur)
{
    Range cran;
    int l, r, mid, tmp, ans1, ans2;
    if (1 < cl && 1 <= cr && linquery(1, cr) > cur)
    {
        cran = Range{1, cl - 1} & obj.query(cur);
        l = cran.l, r = cran.r;
        while (l <= r)
        {
            mid = (l + r) >> 1;
            tmp = linquery(mid, cr);
            if (tmp > cur)
                l = mid + 1, ans1 = mid, ans2 = tmp;
            else
                r = mid - 1;
        }
    }
    else
    {
        cran = Range{cr + 1, n} & obj.query(cur);
        l = cran.l, r = cran.r;
        while (l <= r)
        {
            mid = (l + r) >> 1;
            tmp = linquery(cl, mid);
            if (tmp > cur)
                r = mid - 1, ans1 = mid, ans2 = tmp;
            else    
                l = mid + 1;
        }
    }
    return {ans1, ans2};
}

std::deque<int> que;

std::vector<int> perm(int cccn)
{
    ans.resize(cccn + 1);
    std::pair<int, int> tmp;
    int cur = 0, pos, nxt;

    n = cccn;
    que.clear();

    obj.build();
    
    for (int i = 1; i <= n; ++i)
        cach[i].clear();

    {
        cl = 1, cr = n; int mid;
        while (cl <= cr)
        {
            mid = (cl + cr) >> 1;
            nxt = linquery(cl, mid);
            if (nxt)
            {
                pos = mid;
                cur = nxt;
                cr = mid - 1;
            }
            else
            {
                cl = mid + 1;
            }
        }
    }

    cl = cr = pos;
    ans[pos] = 0;

    while (cur < n)
    {
        tmp = findpos(cur);
        pos = tmp.first; nxt = tmp.second;
        if (cur)
        {
            if (cr < pos)
                for (int i = cr + 1; i < pos; ++i)
                    que.push_back(i);
            else
                for (int i = cl - 1; i > pos; --i)
                    que.push_front(i);
            for (int i = cur + 1; i < nxt; ++i)
            {
                ans[que.front()] = i;
                que.pop_front();
            }
        }
        ans[pos] = cur;
        cl = std::min(cl, pos);
        cr = std::max(cr, pos);
        cur = nxt;
    }
    ans.erase(ans.begin());
    return ans;
}