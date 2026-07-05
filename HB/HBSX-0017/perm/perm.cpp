#include "perm.h"
#include <bits/stdc++.h>
#define ull unsigned long long
using namespace std;

int C, T;

void init(int c, int t)
{
    C = c, T = t;
    return;
}

unordered_map<ull, int> mp;
int res[30005], pos[30005];

int myq(int l, int r)
{
    ull p = (((ull)l << 32) | r);
    return mp.count(p) ? mp[p] : mp[p]=query(l-1,r-1);
}
std::vector<int> perm(int n)
{
    mp.clear();
    memset(pos, -1, sizeof(pos));
    memset(res, -1, sizeof(res));
    int l = 1, r = n, pp = -1;
    while (l <= r)
    {
        int mid = (l + r) >> 1;
        if (myq(l, mid) > 0) r = mid - 1, pp = mid;
        else l = mid + 1;
    }
    l = r = pp;
    // for (int i = 1; i <= n; i++) if (myq(i, i) == 1) l = r = i;
    res[l] = 0, pos[0] = l;
    int lst = -1;
    for (int i = 1; i < n; i++)
    {
        if (myq(l,r) >= i+1)
        {
            for (int j = max(lst,l); j <= r; j++)
                if (res[j] == -1) { res[j] = i, pos[i] = j, lst = j; break; }
            continue;
        }
        lst = -1;
        if (l > 1 && myq(l,r) < i+1 && myq(1,r) >= i+1)
        {
            // int ll = l;
            // while (ll > 1 && myq(ll,r) < i+1) ll--;
            int tl = 1, tr = l-1, pp = -1;
            while (tl <= tr)
            {
                int mid = (tl + tr) >> 1;
                // printf("%d %d %d  %d %d %d\n", i, tl, tr, mid, pp, myq(mid, r));
                if (myq(mid, r) >= i+1) tl = mid + 1, pp = mid;
                else tr = mid - 1;
            }
            if (pp != -1) res[pp] = i, pos[i] = pp, l = pp;
        }
        if (r < n && myq(l,r) < i+1 && myq(l,n) >= i+1)
        {
            // int rr = r; 
            // while (rr < n && myq(l,rr) < i+1) rr++;
            int tl = r+1, tr = n, pp = -1;
            while (tl <= tr)
            {
                int mid = (tl + tr) >> 1;
                if (myq(l, mid) >= i+1) tr = mid - 1, pp = mid;
                else tl = mid + 1;
            }
            if (pp != -1) res[pp] = i, pos[i] = pp, r = pp;
        }
    }
    vector<int> v(n);
    for (int i = 1; i <= n; i++) v[i-1] = res[i];
    // cout << "-------------"; for (int i = 1; i <= n; i++) cout << res[i] << " "; cout << '\n';
    return v;
    // return vector<int>({3,2,5,4,0,1});
}
/*
exile
I think I've seen this film before.
But I didn't like the ending.
You aren't my problems any more.
So what are you defending?
I give so many times.
*/