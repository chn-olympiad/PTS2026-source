#include<bits/stdc++.h>
#include "perm.h"
struct ds{
    int l,r,k,kl,kr;
}tr[40000];
int ans[40000],cnt=1;
bool b[40000],pd;
void init(int c,int t)
{
    if(c==9||c==10)
      pd=0;
    else
      pd=1;
    return;
}
std::vector<int> perm(int n)
{
    cnt=1;memset(b,0,sizeof(b));
    int k,mid,l=0,r=n-1,maxn=0,zk;
    while(l<r)
    {
        mid=(l+r)>>1;
        if(query(l,mid)>maxn)
          r=mid;
        else
          l=mid+1;
    }
    tr[0].l=1;tr[0].r=n-1;
    tr[1].l=tr[1].r=l;
    tr[1].kl=tr[1].kr=0;
    tr[1].k=maxn=1;
    ans[l]=0;b[0]=1;
    int zr=0;
    while(maxn<n)
    {
      if(zr<=maxn)
        zr=query(tr[cnt].l,n-1);
      b[maxn]=1;
      tr[cnt+1]=tr[cnt];++cnt;
      if(zr>maxn)
      {
          r=tr[cnt-1].r;
          k=maxn;
          while(k<=maxn&&r<n)
          {
            r+=1+pd;
            if(r>=n)
              r=n-1;
            k=query(tr[cnt-1].l,r);
          }
          if(pd)
          {
            zk=query(tr[cnt-1].l,r-1);
            if(zk>maxn)
              k=zk,r--;
          }

          tr[cnt].r=r;
          tr[cnt].kr=ans[r]=maxn;
      }
      else
      {
          l=tr[cnt-1].l;
          k=maxn;
          while(k<=maxn&&l>=0)
          {
            l-=1+pd;
            if(l<0)
              l=0;
            k=query(l,tr[cnt-1].r);
          }
          if(pd)
          {
            zk=query(l+1,tr[cnt-1].r);
            if(zk>maxn)
              k=zk,l++;
          }
          tr[cnt].l=l;
          tr[cnt].kl=ans[l]=maxn;
      }
      maxn=tr[cnt].k=k;
    }
    l=r=tr[1].l;maxn=0;
    for(int i=2;i<=cnt;i++)
    {
        l=tr[i].l;r=tr[i].r;
        if(l==tr[i-1].l)
          l=tr[i-1].r;
        if(r==tr[i-1].r)
          r=tr[i-1].l;
        for(int j=l;j<=r;j++)
          if(!ans[j]&&j!=tr[1].l)
          {
            while(b[maxn])
              maxn++;
            b[maxn]=1;
            ans[j]=maxn;
          }
        l=tr[i].l;r=tr[i].r;
    }
    std::vector<int> ss;
    ss.clear();
    for(int i=0;i<n;i++)
    {
        ss.push_back(ans[i]);
    }

    return ss;
}
