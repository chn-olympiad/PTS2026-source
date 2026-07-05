#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;
ll Case;
void init(int c, int t)
{
    Case = c;
    return ;
}
bool check(ll l, ll r)
{
    return (query(l, r) != 0);
}
ll find(ll n)
{
    ll l = 0, r = n - 1, mid;
    while (l <= r)
    {
        mid = (l + r) >> 1;
        if (check(l, mid))
        {
            r = mid - 1;
        }
        else
        {
            l = mid + 1;
        }
    }
    return l;
}
vector<int> perm(int n)
{
    vector<int> ans(n, -1);
    ll id0 = find(n);
    ans[id0] = 0;
    // cout << id0 << '\n';
    ll l = id0, r = id0, now = 1, idl = id0, idr = id0;
    while (l >= 0 && r < n)
    {
        ll lt = 0, rt = 0, tl = l, tr = r;
        // cout << now << '\n';
        if (Case != 9 && Case != 10 && query(0, r) > now)
        {
            while (1)
            {
                if (l == 0) break ;
                l--;
                lt = query(l, r);
                if (lt > now) break ;
            }
        }
        else
        {
            while (1)
            {
                if (r == n - 1) break ;
                r++;
                rt = query(l, r);
                if (rt > now) break ;
            }
        }
        if (lt > now)
        {
            // cout << l << '\n';
            ans[l] = now++;
            r = tr;
            while (now < lt)
            {
                if (idl != l) 
                {
                    idl--;
                    if (ans[idl] == -1) ans[idl] = now++;
                }
                else
                {
                    idr++;
                    if (ans[idr] == -1) ans[idr] = now++;
                }
            }
        }
        else if (rt > now)
        {
            // cout << r << '\n';
            ans[r] = now++;
            l = tl;
            while (now < rt)
            {
                if (idl != l) 
                {
                    idl--;
                    if (ans[idl] == -1) ans[idl] = now++;
                }
                else
                {
                    idr++;
                   if (ans[idr] == -1)  ans[idr] = now++;
                }
            }
        }
        else
        {
            break ;
        }
    }
    return ans;
}