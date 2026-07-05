#include "perm.h"
void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    std::vector<int> ans;
    bool p;
    int l=0,r=n-1,mid,a[n+1],ls;
    for(int i=0;i<n;i++) a[i]=0;
    while(l<=r)
    {
        mid=(l+r)/2+1;
        if(query(l,mid)==1&&l!=mid) r=mid;
        else l=mid;
    }
    ls=l;
    a[ls]=0;
    a[0]=query(1,n);
    a[n]=query(0,n-1);
    for(int i=1;i<n;i++)
    {
        p=1;
        for(int j=0;j<n;j++)
        {
            if(query(j,ls)==i+1) a[j-1]=i;
        }
    }
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}
