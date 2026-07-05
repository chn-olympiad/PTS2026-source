#include "perm.h"

void init(int c, int t) 
{
    return;
}
std::vector<int> ans;
std::unordered_map<long long, int>p;
int fh(int n, int x, int y)
{
    if(p[x * n + y] == 0)p[x * n + y] = query(x, y);
    return p[x * n + y];
}
std::pair<int, int> c1(int n, int l, int r, int L, int now)//
{
    int res = r, k = fh(n, L, r);
    while(l <= r)
    {
        int mid = (l + r) >> 1;
        if(fh(n, L, mid) > now)
        {
            r = mid - 1;
            res = mid;
            k = fh(n, L, mid);
        }
        else
        {
            l = mid + 1;
        }
    }
    return {res, k};
}
std::pair<int, int> c2(int n, int l, int r, int R, int now)//
{
    int res = l, k = fh(n, l, R);
    while(l <= r)
    {
        int mid = (l + r) >> 1;
        if(fh(n, mid, R) > now)
        {
            l = mid + 1;
            res = mid;
            k = fh(n, mid, R);
        }
        else
        {
            r = mid - 1;
        }
    }
    return {res, k};
}
void dfs(int now, int L, int R, int n, std::stack<int> q)
{
    if(L == 0 && R == n - 1)
    {
        return;
    }
    if(fh(n, 0, R) > now)
    {
        std::pair<int, int> a = c2(n, 0, L - 1, R, now);
        int res = a.first, k = a.second;
        //std::cout << res << " " << k << "\n";
        ans[res] = now;
        for(int i = res + 1; i < L; i++) q.push(i);
        for(int i = now + 1; i < k; i++)
        {
            ans[q.top()] = i;
            q.pop();
        }
        dfs(k, res, R, n, q);
    }
    else
    {
        std::pair<int, int> a = c1(n, L, n - 1, L, now);
        int res = a.first, k = a.second;
        ans[res] = now;
        for(int i = R + 1; i < res; i++) q.push(i);
        for(int i = now + 1; i < k; i++)
        {
            ans[q.top()] = i;
            q.pop();
        }
        dfs(k, L, res, n, q);
    }
}
std::vector<int> perm(int n) 
{
    ans.clear();
    p.clear();
    ans.resize(n);
    int l = 0, r = n - 1;
    int res = n - 1;
    while(l <= r)
    {
        int mid = (l + r) >> 1;
        if(fh(n, l, mid))
        {
            r = mid - 1;
            res = mid;
        }
        else
        {
            l = mid + 1;
        }
    }
    //~ std::cout<<res<<" ";
    std::stack<int> st;
    dfs(1, res, res, n, st);
    //~ for(int i = 0; i < n; i++)std::cout << ans[i] << " ";
    return ans;
}
