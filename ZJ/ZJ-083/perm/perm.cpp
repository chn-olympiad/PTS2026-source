#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
constexpr int maxn=3e4+14;

//int query(int l,int r);
void init(int c,int t)
{
    return ;
}
std::vector<int>perm(int n)
{
    vector<int>ans(n);
    vector<bool>vis(n,0);
    int zero=-1;
    for(int i=0;i<n;++i)
    {
        ans[i]=-1;
    }
    int L0=0,R0=n-1;
    while(L0<=R0)
    {
        int mid=(L0+R0)>>1;
        if(query(0,mid)==0)
        {
            L0=mid+1;
        }
        else
        {
            zero=mid;
            R0=mid-1;
        }
    }
    ans[zero]=0;
    vis[0]=1;
    int now_L=zero,now_R=zero;
    int last_zhi=1;
    for(int i=1;i<n;++i)
    {
        if(vis[i])
        {
            continue;
        }
        if(query(0,now_R)>i)//L
        {
            int pos=-1,zhi=-1;
            int l=0,r=now_L-1;
            while(l<=r)
            {
                int mid=(l+r)>>1;
                int que=query(mid,now_R);
                if(que>i)
                {
                    pos=mid;
                    zhi=que;
                    l=mid+1;
                }
                else
                {
                    r=mid-1;
                }
            }
            ans[pos]=i;
            vis[i]=1;
            if(zhi>last_zhi+1)
            {
                for(int j=pos+1,l=i+1;j<=now_R&&l<last_zhi;++j)
                {
                    if(ans[j]==-1)
                    {
                        ans[j]=l;
                        vis[l]=1;
                        ++l;
                    }
                }
            }
            last_zhi=zhi;
        }
        else//R
        {
            int pos=-1,zhi=-1;
            int l=now_R+1,r=n-1;
            while(l<=r)
            {
                int mid=(l+r)>>1;
                int que=query(now_L,mid);
                if(que>i)
                {
                    pos=mid;
                    zhi=que;
                    r=mid-1;
                }
                else
                {
                    l=mid+1;
                }
            }
            ans[pos]=i;
            vis[i]=1;
            if(zhi>last_zhi+1)
            {
                for(int j=pos-1,l=i+1;j>=now_L&&l<last_zhi;++j)
                {
                    if(ans[j]==-1)
                    {
                        ans[j]=l;
                        vis[l]=1;
                        ++l;
                    }
                }
            }
            last_zhi=zhi;
        }
    }

    return ans;
}
