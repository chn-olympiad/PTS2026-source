#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=3e4+5;
int a[maxn],vis[maxn],vis1[maxn];

void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    for(int i=0;i<n;i++)
        a[i]=-1;
    for(int i=0;i<n;i++)
        vis[i]=0;
     for(int i=0;i<n;i++)
        vis1[i]=0;
    int l=0,r=n-1;
    while(l<r)
    {
        int mid=((l+r)/2);
        if(query(l,mid)!=0)
        {
            r=mid;
        }
        else
        {
            l=mid;
        }
    }
    a[l]=0;
    vis1[0]=1;
    bool flag1=0,flag2=0;
    if(l<=n-2)
    {
        int x=query(l,l+1);
        vis[x]=1;
        for(int i=l+2;i<n;i++)
        {
            int ret=query(l,i);
            if(ret>1)
                flag1=1;
            if(ret!=x)
            {
                a[i]=x;
                vis1[x]=1;
                x=ret;
                vis[x]=1;
            }
        }
    }
    if(l>0)
    {
        int x=query(l-1,l);
        vis[x]=1;
        for(int i=l-2;i>=0;i--)
        {
            int ret=query(i,l);
            if(ret>1)
                flag2=1;
            if(ret!=x)
            {
                a[i]=x;
                vis1[x]=1;
                x=ret;
                vis[x]=1;
            }
        }
    }
    if(flag1)
    {
        int ret=1;
        for(int i=l+1;i<n;i++)
        {
            if(a[i]!=-1)
                continue;
            while(vis[ret])
                ret++;
            a[i]=ret;
            vis1[ret]=1;
            ret++;
        }
        ret=1;
        for(int i=0;i<l;i++)
        {
            if(a[i]!=-1)
                continue;
            while(vis1[ret])
                ret++;
            a[i]=ret;
            vis1[ret]=1;
            ret++;
        }
    }
    else
    {
        int ret=1;
        for(int i=l-1;i>=0;i--)
        {
            if(a[i]!=-1)
                continue;
            while(vis[ret])
                ret++;
            a[i]=ret;
            vis1[ret]=1;
            ret++;
        }
        ret=1;
        for(int i=l+1;i<n;i++)
        {
            if(a[i]!=-1)
                continue;
            while(vis1[ret])
                ret++;
            a[i]=ret;
            vis1[ret]=1;
            ret++;
        }
    }
    vector<int> vv;
    for(int i=0;i<n;i++)
        vv.push_back(a[i]);
    return vv;
}
