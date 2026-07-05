#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
const int N = 30520;

void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    vector<int> ans(n);
    int li = 0,ri = n - 1;
    bool vis[N];
    memset(vis,0,sizeof(vis));
    while(li < ri)
    {
        int mid = (li + ri) / 2;
        if(query(li,mid) == 0)
            li = mid + 1;
        else
            ri = mid;
    }
    int now = 0;
    ans[li] = 0,vis[li] = 1;

    while(now < n - 1)
    {
        if(query(0,ri) == now + 1)
        {
            int val = now + 1;
            int u = ri,v = n - 1;
            while(u <= v)
            {
                int mid = (u + v) / 2;
                int vn = query(li,mid);
                if(vn == now + 1)
                    u = mid + 1;
                else
                {
                    v = mid - 1;
                    ri = mid;
                    val = vn;
                }
            }
            ans[ri] = now + 1,vis[ri] = 1;
            int s = now + 2;
            for(int i = li; i <= ri; i++)
                if(!vis[i])
                {
                    if(s >= val)
                        break;
                    ans[i] = s,vis[i] = 1;
                    s++;
                }
          now = val - 1;
        }
        else
        {
            int val = now + 1;
            int u = 0,v = li;
            while(u <= v)
            {
                int mid = (u + v) / 2;
                int vn = query(mid,ri);
                if(vn == now + 1)
                    v = mid - 1;
                else
                {
                    u = mid + 1;
                    li = mid;
                    val = vn;
                }
            }
            ans[li] = now + 1,vis[li] = 1;
            int s = now + 2;
            for(int i = li; i <= ri; i++)
                if(!vis[i])
                {
                    if(s >= val)
                        break;
                    ans[i] = s,vis[i] = 1;
                    s++;
                }
            now = val - 1;

        }
    }
    return ans;
}
