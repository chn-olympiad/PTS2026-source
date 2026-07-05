#include "prem.h"
#include <bits/stdc++.h>
int C,T;
void init(int c, int t)
{
    C=c;
    T=t;
    return;
}
int ans[30010], pos[30010];
std::vector<int> perm(int n)
{
    for(int i=0; i<n; i++) ans[i] = pos[i] = -1;
    int l = 0, r = n-1, res = 0;
    while(l <= r)
    {
        int mid = (l+r)/2;
        int q = query(0,mid);
        if(q > 0)
        {
            res = q;
            r = mid-1;
        }
        else l = mid+1;
    }
    ans[res] = 0;
    pos[0] = res;
    int ml = res, mr = res, Q = query(ml,mr), ms = res+1;
    for(int i=1; i<n; i++)
    {
        if(Q > i)
        {
            for(int j=ms; j<mr; j++)
            {
                if(ans[j] == -1)
                {
                    ans[j] = i;
                    pos[i] = j;
                    ms = j+1;
                    break;
                }
            }
            continue;
        }
        l = 0, r = ml-1, res = -1;
        while(l <= r)
        {
            int mid = (l+r)/2;
            int q = query(mid,mr);
            if(q > i)
            {
                Q = q;
                l = mid+1;
                res = mid;
            }
            else r = mid-1;
        }
        if(res != -1)
        {
            ans[res] = i;
            pos[i] = res;
            ml = res;
            if(res != ml-1) ms = res+1;
            continue;
        }
        l = mr+1, r = n-1, res = -1;
        while(l <= r)
        {
            int mid = (l+r)/2;
            int q = query(ml,mid);
            if(q > i)
            {
                Q = q;
                r = mid-1;
                res = mid;
            }
            else l = mid+1;
        }
        ans[res] = i;
        pos[i] = res;
        mr = res;
    }
    std::vector <int> Ans;
    for(int i=0; i<n; i++) Ans.push_back(ans[i]);
    return Ans;
}
