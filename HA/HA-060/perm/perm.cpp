#include "perm.h"
#include<bits/stdc++.h>
void init(int c,int t)
{

}
std::vector<int> perm(int n)
{
    auto ask=[&](int l,int r)
    {
        if(l>r)
            return 0;
        return query(l-1,r-1);
    };
    using namespace std;
    vector<int>suff(n+10),pref(n+10);
    int z;
    suff[n+1]=pref[0]=n;
    vector<int>res(n+10);
    vector<int>vip;
    for(int i=n;;--i)
    {
        suff[i]=ask(1,i-1);
        if(suff[i]==0)
        {
            z=i;
            break;
        }
        if(suff[i]!=suff[i+1])
        {
            vip.push_back(i);
            res[i]=suff[i];
        }
    }
    for(int i=1;i<z;++i)
    {
        pref[i]=ask(i+1,n);
        if(pref[i]!=pref[i-1])
        {
            vip.push_back(i);
            res[i]=pref[i];
        }
    }
    set<int>bst;
    for(int i=1;i<n;++i)
        bst.insert(i);
    for(int x:vip)
        bst.erase(res[x]);
    sort(vip.begin(),vip.end(),[&](int i,int j)
         {
             return res[i]<res[j];
         });
    int l=z,r=z;
    for(int idx:vip)
    {
//        assert(!(l<=idx&&idx<=r));
        int mex=min(pref[min(l,idx)-1],suff[max(idx,r)+1]);
        auto work=[&](int i)
        {
//            assert(!bst.empty());
            if(*bst.begin()==mex)
            {
//                assert(bst.size()>1);
                res[i]=*next(bst.begin());
                bst.erase(next(bst.begin()));
            }
            else
            {
                res[i]=*bst.begin();
                bst.erase(bst.begin());
            }
        };
        if(idx<l)
        {
            for(int i=idx+1;i<l;++i)
                work(i);
            l=idx;
        }
        else
        {
            for(int i=r+1;i<idx;++i)
                work(i);
            r=idx;
        }
    }
    vector<int>ans(res.begin()+1,res.begin()+n+1);
    return ans;
}
