#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

namespace yl
{
#define rg register
    const int N=3e4;
    int n,nxt[N+5];vector<int>ans;
    map<pair<int,int>,int>q;
    #define getq(x,y) (q.count({(x),(y)})?q[{(x),(y)}]:q[{(x),(y)}]=query((x),(y)))
    
    inline vector<int> solve()
    {
        ans.clear(),q.clear();
        for(rg int i=0;i<n;++i)
            nxt[i]=i+1,ans.push_back(-1);
        
        int l=0,r=n-1,mid,res=0;
        while(l<=r)
        {
            mid=((l+r)>>1);
            if(getq(l,mid)) res=mid,r=mid-1;
            else l=mid+1;
        }ans[l=r=res]=0;
        for(rg int i=1,l2,r2;i<n;++i)
        {
            if(getq(l,r)>i)
            {
                while(~ans[nxt[l]]) nxt[l]=nxt[nxt[l]];
                ans[nxt[l]++]=i;
                continue;
            }
            if(getq(0,r)>i)
            {
                l2=0,r2=l-1;
                while(l2<=r2)
                {
                    mid=((l2+r2)>>1);
                    if(getq(mid,r)>i) res=mid,l2=mid+1;
                    else r2=mid-1;
                }ans[l=res]=i;
            }else
            {
                l2=r+1,r2=n-1;
                while(l2<=r2)
                {
                    mid=((l2+r2)>>1);
                    if(getq(l,mid)>i) res=mid,r2=mid-1;
                    else l2=mid+1;
                }ans[r=res]=i;
            }
        }return ans;
    }
#undef rg
}

void init(int c,int t){return ;}
std::vector<int> perm(int n){return yl::n=n,yl::solve();}