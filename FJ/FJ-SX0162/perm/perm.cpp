// Expection: 100pts
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
unordered_map<int,int>mp[30005];    // 最后 10min 发现貌似加个记忆化就能过了，草
void init(int c,int t)
{
    return;
}
int getmex(int x,int y)
{
    if(mp[x].count(y))
    {
        return mp[x][y];
    }
    return mp[x][y]=query(x,y);
}
vector<int> perm(int n)
{
    int L=0,R=0,mex=0,inf=0x3f3f3f3f;
    vector<int>ans(n,-1);
    set<int>s;
    for(int i=0;i<n;i++)
    {
        s.insert(i);
    }
    for(int i=0;i<n;i++)
    {
        // printf("i=%d, L=%d, R=%d, mex=%d\n",i,L,R,mex);
        int l,r;
        if(!i)
        {
            l=0, r=n-1;
            while(l<r)
            {
                int mid=(l+r)>>1;
                if(getmex(l,mid))
                {
                    r=mid;
                }
                else
                {
                    l=mid+1;
                }
            }
            L=R=l, mex=1;
        }
        else if(mex>i)
        {
            auto it=s.lower_bound(L);
            ans[*it]=i;
            s.erase(it);
            continue;
        }
        else if(L==0 || getmex(L,n-1)>i)
        {
            int j,mn=inf;
            for(j=1; R+j<n; j<<=1)
            {
                if(getmex(L,R+j)>i)
                {
                    break;
                }
            }
            l=R+(j>>1)+1, r=min(n-1,R+j);
            // printf("%d is in [%d,%d]\n",i,l,r);
            while(l<r)
            {
                int mid=(l+r)>>1, val=getmex(L,mid);
                if(val>i)
                {
                    r=mid;
                    mn=min(mn,val);
                }
                else
                {
                    l=mid+1;
                }
            }
            R=l, mex=(mn<inf ? mn : getmex(L,R));
        }
        else
        {
            int j,mn=inf;
            for(j=1; L-j>=0; j<<=1)
            {
                if(getmex(L-j,R)>i)
                {
                    break;
                }
            }
            l=max(0,L-j), r=L-(j>>1)-1;
            // printf("%d is in [%d,%d]\n",i,l,r);
            while(l<r)
            {
                int mid=(l+r)>>1, val=getmex(mid+1,R);
                if(val>i)
                {
                    l=mid+1;
                    mn=min(mn,val);
                }
                else
                {
                    r=mid;
                }
            }
            L=l, mex=(mn<inf ? mn : getmex(L,R));
        }
        ans[l]=i;
        s.erase(l);
    }
    return ans;
}
// TeamA$2026SX_Day2*AC~