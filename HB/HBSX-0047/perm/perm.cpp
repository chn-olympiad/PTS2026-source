#include <bits/stdc++.h>
#include "perm.h"
std::freopen("perm.in","r",stdin);
std::freopen("perm.out","w",stdout);
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    int l[30005],r[30005],pmin[30005],amin[30005],ans[30005],pos[30005];
    std::vector <int> a;
    int c,t;
    init(c,t);
    while(t--)
    {
        for(int i=0;i<n;i++)
    {
        l[i]=0;
        r[i]=n-1;
        ans[i]=pos[i]=-1;
    }
    for(int i=1;i<n;i++)
        amin[i]=query(0,i-1);
    for(int i=0;i<n-1;i++)
        pmin[i]=query(i+1,n-1);
    amin[0]=0;pmin[n-1]=0;
    ans[0]=pmin[0],ans[n-1]=amin[n-1];
    for(int i=0;i<n;i++)
    {
        if(i>0)
        {
            if(pmin[i]<pmin[i-1])
            {
                ans[i]=pmin[i];
                pos[pmin[i]]=i;
                for(int j=pmin[i]+1;j<pmin[i-1];j++)
                    l[j]=i;
            }
        }
    }
    for(int i=n-2;i>=0;i--)
    {
        if(amin[i]<amin[i+1])
        {
            ans[i]=amin[i];
            pos[amin[i]]=i;
            for(int j=amin[i]+1;j<amin[i+1];j++)
                r[j]=i;
        }
    }
    for(int i=0;i<n;i++)
    {
        if(pos[i]==-1)
            continue;
        for(int j=l[i];j<=r[i];j++)
            if(ans[j]==-1)
        {
            ans[j]=i;
            break;
        }
    }
    for(int i=0;i<n;i++)
        a.push_back(ans[i]);
    return a;
    }
}
