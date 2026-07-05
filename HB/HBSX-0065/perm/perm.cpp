#include <bits/stdc++.h>
#include "perm.h"
#define N 30005
using namespace std;
int num,wn;
void init(int c,int t){num=c;return;}
int MAX(int a,int b){return a>b?a:b;}
int MIN(int a,int b){return a<b?a:b;}

int bs(int l,int r,int tar,int edge)
{
    int mid,res=-1;
    while(l<=r)
    {
        mid=l+r>>1;
        if(query(min(edge,mid),max(edge,mid))>=tar)
        {
            if(edge>mid)l=mid+1;
            else r=mid-1;
            res=mid;
        }
        else 
        {
            if(edge>mid)r=mid-1;
            else l=mid+1;
        }
    }return res;
}

int vis[N<<2];
#define mid (l+r>>1)
#define ls p<<1
#define rs p<<1|1
void up(int p){vis[p]=vis[ls]+vis[rs];}
void build(int p,int l,int r)
{
    vis[p]=0;
    if(l==r)return ;
    build(ls,l,mid);
    build(rs,mid+1,r);
    up(p);
}
int query(int p,int l,int r,int ql,int qr)
{
    if(ql<=l && r<=qr)return vis[p];
    int res=0;
    if(mid>=ql)res+=query(ls,l,mid,ql,qr);
    if(mid+1<=qr)res+=query(rs,mid+1,r,ql,qr);
    return res;    
}
void change(int p,int l,int r,int x)
{
    if(l==r)
    {
        vis[p]=1;
        return;
    }
    if(x<=mid)change(ls,l,mid,x);
    else change(rs,mid+1,r,x);
    up(p);
}
int findfirst(int ql,int qr)
{
    int l=ql,r=qr+1;
    while(l<r)
    {
        if(query(1,0,wn-1,l,mid)<mid-l+1)
        {
            r=mid;
        }
        else l=mid+1;
    }
    return r;
}
#undef mid

vector<int>perm(int n)
{
    wn=n;
    vector<int>ans(n);
    int llim=-1,rlim=-1;
    build(1,0,n-1);
    {
        int l=0,r=n,res=-1;
        while(l<r)
        {
            int mid=l+r>>1;
            if(query(l,mid)==0)//if not in the left zone
            {
                l=mid+1;
            }
            else 
            {
                r=mid;
            }
            
        }
        llim=rlim=l;
        change(1,0,n-1,l);
        ans[l]=0;
    }
    for(int i=1;i<n;)
    {
        int tar=i+1;
        int midres=query(llim,rlim);
        if(midres>=tar)
        {
            for(int j=i;j<midres;j++)
            {
                int idx=findfirst(llim,rlim);
                // cout<<llim<<" "<<rlim<<" "<<idx<<"\n";
                change(1,0,n-1,idx);
                ans[idx]=j;
            }
            i=midres-1; 
        }
        else if(query(0,rlim)>=tar)//in left
        {
            int idx=bs(0,llim,tar,rlim);
            if(idx!=-1)
            {
                change(1,0,n-1,idx);
                ans[idx]=i;
                llim=idx;
            }
        }
        else
        {
            int idx=bs(rlim,n-1,tar,llim);
            if(idx!=-1)
            {
                change(1,0,n-1,idx);
                ans[idx]=i;
                rlim=idx;
            }
        }
        i++;
    }
    // for(int i:ans)cout<<i<<" ";
    // cout<<"\n";
    return ans;
    // return vector<int>{};
}
