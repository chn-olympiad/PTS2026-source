#include "perm.h"

void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    std::vector<int> a;
    for(int i=0;i<n;i++)
    {
        a.push_back(-1);
    }
    std::vector<int> b;
    for(int i=0;i<n;i++)
    {
        b.push_back(0);
    }
    int last=n;
    int pos=0;
    for(pos=0;pos<n-1;pos++)
    {
        int ans=query(pos+1,n-1);
        if(last>ans)
        {
            a[pos]=ans;
            b[ans]=1;
            last=ans;
        }
        if(ans==0) break;
    }
    last=n+1;
    for(int i=n-1;i>pos;i--)
    {
        int ans=query(0,i-1);
        if(last>ans)
        {
            a[i]=ans;
            b[ans]=1;
            last=ans;
        }
    }
    for(int l=0,r=n-1,use=n-1;l<r;)
    {
        if(a[l]<a[r])
        {
            r--;
            while(r>=0 && a[r]==-1)
            {
                while(use>=0 && b[use]==1) use--;
                if(b[use]==0)
                {
                    a[r]=use;
                    b[use]=1;
                }
                r--;
            }
        }
        else
        {
            l++;
            while(l<n && a[l]==-1)
            {
                while(use>=0 && b[use]==1) use--;
                if(b[use]==0)
                {
                    a[l]=use;
                    b[use]=1;
                }
                l++;
            }
        }
    }
    return a;
}
