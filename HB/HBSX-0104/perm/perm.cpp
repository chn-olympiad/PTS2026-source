#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N=3e3+5;

struct node
{
    int l,r;
};
void init(int c,int t)
{
    return;
}
std::vector<int> perm(int n)
{
    vector<int>a;
    map<node,int>f;
    int g[N],kn[N],num[N],ans[N];
    for(int i=1;i<=n;i++)g[i]=0;
    for(int i=1;i<=n;i++)ans[i]=0;


    int l=0,r=n-1,wh0=0;
    while(l<=r)
    {
        int mid=(l+r)/2;
        int x=query(l,mid);
        f[node{l,mid}]=x;
        if(x)
        {
            r=mid-1;
            wh0=mid;
        }
        else l=mid+1;
    }


    int now=wh0,cnt=0,t=1,mid=now;
    while(mid>0)
    {
        int l=0,r=mid;
        while(l<=r)
        {
            mid=(l+r)/2;
            int x;
            if(f[node{mid,now}])x=f[node{mid,now}];
            else 
            {
                x=query(mid,now);
                f[node{mid,now}]=x;
            }
            g[mid]=x;
            if(x-t)l=mid+1;
            else r=mid-1;
        }
        if(g[mid]-t==0)break;
        kn[t]=mid;
        ans[mid]=t;
        for(int i=1;i<=g[mid]-t;i++)ans[mid+i]=t+i;
        num[++cnt]=t;
        t=g[mid];
    }
    int kl=cnt;

    if(!cnt)now=wh0;
    else now=kn[t];
    int tr=now-1;
    mid=now;
    while(mid<n)
    {
        int l=mid,r=n-1;
        while(l<=r)
        {
            mid=(l+r)/2;
            int x;
            if(f[node{now,mid}])x=f[node{now,mid}];
            else
            {
                x=query(now,mid);
                f[node{now,mid}]=x;
            }
            g[mid]=x;
            if(x-t)r=mid-1;
            else l=mid+1;
        }
        if(g[mid]-t==0)break;
        kn[t]=mid;
        ans[mid]=t;
        num[++cnt]=t;
        t=g[mid];
    }
    int kr=cnt;

    now=n-1;
    mid=tr;
    while(mid>0)
    {
        int l=0,r=mid;
        while(l<=r)
        {
            mid=(l+r)/2;
            int x;
            if(f[node{mid,now}])x=f[node{mid,now}];
            else 
            {
                x=query(mid,now);
                f[node{mid,now}]=x;
            }
            g[mid]=x;
            if(x-t)l=mid+1;
            else r=mid-1;
        }
        if(g[mid]-t==0)break;
        kn[t]=mid;
        ans[mid]=t;
        num[++cnt]=t;
        t=g[mid];
    }
    int can=tr+2;
    for(int i=kl+1;i<=kr;i++)
    {
        for(int j=num[i-1];j<=num[i];j++)
        {
            while(ans[can])can++;
            ans[can]=j;
        }
    }
    int lc=can;
    can=n-1;
    for(int i=kr+1;i<=cnt;i++)
    {
        for(int j=num[i-1];j<=num[i];j++)
        {
            while(ans[can])
                if(can==lc)
                    can=tr;
                else 
                    can--;
            ans[can]=j;
        }
    }
    int llc=can;
    can=0;
    for(int j=n-1-num[cnt];j<=n-1;j++)
    {
        while(ans[can])
            if(can==tr)can=llc-1;
            else if(can>tr)can--;
            else can++;
        ans[can]=j;
    }
    for(int i=0;i<=n-1;i++)a.push_back(ans[i]);
    return a;
}
