#include "perm.h"
#include <bits/stdc++.h>
#define mkp make_pair
#define REP(i,j,k) for(long long i=(j);(i)<=(k);i++)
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
    int zp=0,tot=0;
    auto qz=[&zp,&rg,&q,&tot](int l,int r)
    {
        if(l>r) swap(l,r);
        q[++tot]=query(l,r);
        rg[tot]=(mkp(l,r));
        return q[tot];
    };
    auto un=[](pr a,pr b)
    {
        pr c={-1,-1};
        if(a>b) swap(a,b);
        if(b.first>a.second) return c;
        else return mkp(b.first,min(b.second,a.second)); 
    };
    vector<pr> p_s(n-1,mkp(0,n-1));

    int p0=0;
    {
        int l=p_s[0].first,r=p_s[0].second;
        int vp=0;
        while(l<r)
        {
            int mid=(l+r+1)>>1;
            int t=qz(mid,r);
            if(vp>t) 
            {
                REP(i,t+1,vp)
                {
                    p_s[i]=un(p_s[i],mkp(l,mid-1));
                }
            }
            REP(i,0,t)
            {
                p_s[i]=un(p_s[i],mkp(mid,r));
            }
        }            
    }
}