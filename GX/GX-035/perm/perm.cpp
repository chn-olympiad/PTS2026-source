#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> a;
    bool b[n];
    bool b1[n];
    int i;
    for(i=0;i<n;i++)
    {
        b[i]=b1[n]=0;
    }
    int o=-1,u=-1;
    for(i=1;i<n;i++)
    {
        u=query(i,n-1);
        if(u!=o)
        {
            a[i]=u;
            b[i]=1;
            b1[u]=1;
        }
        o=u;
    }
    o=-1,u=-1;
    for(i=n-2;i>=0;i--)
    {
        u=query(0,n-2);
        if(u!=o)
        {
            a[i]=u;
            b[i]=1;
            b1[u]=1;
        }
        o=u;
    }
    int j=0;
    for(i=0;i<=n;i++)
    {
        if(b[i]==0)
        {
            while(b1[j])
            {
                j++;
            }
            a[i]=j;
            j++;
        }
    }
    return a;
}
