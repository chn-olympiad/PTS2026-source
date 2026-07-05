#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> v(n);
    int l,r,ans;
    l = 0;
    r = n-1;
    while(l<=r)
    {
        int mid = (l+r)/2;
        if(query(l,mid)==0)
        {
            l = mid+1;
        }
        else
        {
            r = mid-1;
            ans = mid;
        }
    }
    l = ans;
    r = ans;
    v[ans] = 1;
    for(int i = 1;i<=n-1;i++)
    {
        int x = query(l,r);
        for(;i<x;i++)
        {
            if(i>=n)
            {
                break;
            }
            auto it = find(v.begin()+l,v.begin()+r+1,0);
            *it = i+1;
        }
        if(i>=n)
        {
            break;
        }
        if(l!=0&&query(0,r)!=i)
        {
            int ll = 0,rr = l-1;
            while(ll<=rr)
            {
                int mid = (ll+rr)/2;
                if(query(mid,r)==i)
                {
                    rr = mid-1;
                }
                else
                {
                    ll = mid+1;
                    ans = mid;
                }
            }
            l = ans;
            v[ans] = i+1;
        }
        else
        {
            int ll = r+1,rr = n-1;
            while(ll<=rr)
            {
                int mid = (ll+rr)/2;
                if(query(l,mid)==i)
                {
                    ll = mid+1;
                }
                else
                {
                    rr = mid-1;
                    ans = mid;
                }
            }
            r = ans;
            v[ans] = i+1;
        }
    }
    for(int i = 0;i<=n-1;i++)
    {
        v[i]--;
    }
    return v;
}
