#include "perm.h"
#include <bits/stdc++.h>
#define mkp make_pair
using namespace std;
void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    using pr=pair<int,int>;
    vector<int> q(2*n+10,0);
    vector<pr> rg(2*n+10,mkp(0,0));
    vector<int> ans(n,0);
    int zp=0,tot=0;
    auto qz=[&zp,&rg,&q,&tot](int l,int r)
    {
        if(l>r) swap(l,r);
        q[++tot]=query(l,r);
        rg[tot]=(mkp(l,r));
        return q[tot];
    };

    int p_0=0,p_1=0;
    {
        int l=0,r=n-1;
        while(l<r)
        {
            int mid=(l+r)>>1;
            int t=qz(l,mid);
            if(t) r=mid;
            else l=mid+1;
        }
        p_0=l;
    }
    // {
    //     int l=0,r=n-1;
    //     while(l<r)
    //     {
    //         int mid=(l+r)>>1;
    //         int t=qz(l,mid);
    //         if(t>1) r=mid;
    //         else l=mid+1;
    //     }
    //     p_1=r;
    // }
    {
        int l=p_0,r=min(p_0+1,n-1),k=1,w=n-1;
        bool ld=(l==0),rd=(r==n-1);

        for(int i=1;i<n||(ld&&rd);)
        {
            bool suc=0;int t=0;
            for(int j=r+1;j<n;j++)
            {
                t=qz(l,j);
                if(t>k)
                {
                    ans[i]=j;                              
                    suc=1;
                    r=j;rd==(r==n-1);
                    break;                                       
                }
            }
            if(!suc)
            {
                for(int j=l-1;j>=0;j--)
                {
                    int t=qz(l,j);
                    if(t>k)
                    {
                        ans[i]=j;                     
                        l=j;ld==(r==n-1);
                        break;                                       
                    }
                }
            }
            ++i;
            for(;i<t-1;i++)
            {
                for(int j=l;j<=r;j++)
                {
                    if(j!=p_0&&!ans[j])
                    {
                        ans[j]=++k;
                    }
                }
            }
        }
    }
    return ans;
}