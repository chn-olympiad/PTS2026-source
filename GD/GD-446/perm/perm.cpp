#include<bits/stdc++.h>
#include "perm.h"
const int zxr_maxn=30005;
long long zxr_l[zxr_maxn],zxr_r[zxr_maxn];
int zxr_fnd(int x,int y,int z,int n)
{
    if(z==0)
    {
        int l=0,r=x-1;
        while(l<r)
        {
            int md=(l+r+1)/2;
            if(zxr_r[md]>y)l=md;
            else r=md-1;
        }
        return l;
    }
    else
    {
        int l=x+1,r=n-1;
        while(l<r)
        {
            int md=(l+r-1)/2;
            if(zxr_l[md]>y)r=md;
            else l=md+1;
        }
        return l;
    }
}
void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    std::vector<int> a(n);
    std::deque<int> f;
    int x=n,y,z=0;
    for(int i=0;i<n;i++)
    {
        zxr_l[i]=query(0,i);
        if(zxr_l[i])x=std::min(x,i);
        zxr_r[i]=query(i,n-1);
    }
    y=x;
    while(x>0||y<n-1)
    {
        int zz=std::min(zxr_l[y],zxr_r[x]);
        for(int i=z+1;i<zz;i++)
        {
            a[f.front()]=i;
            f.pop_front();
        }
        z=zz;
        if(zxr_l[y]>z)
        {
            int xx=zxr_fnd(x,z,0,n);
            for(int i=x-1;i>xx;i--)f.push_front(i);
            x=xx;
            a[x]=z;
        }
        else
        {
            int yy=zxr_fnd(y,z,1,n);
            for(int i=y+1;i<yy;i++)f.push_back(i);
            y=yy;
            a[y]=z;
        }
    }
    for(int i=z+1;i<n;i++)
    {
        a[f.front()]=i;
        f.pop_front();
    }
    return a;
}