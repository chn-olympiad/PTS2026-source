#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define ro(i,r,l) for(int i=r;i>=l;i--)
const int N=3e4+5;
int Case,T;
void init(int c,int t){
    Case=c,T=t;
    return;
}
vector<int>p,qr;
namespace DSU{
    int fa[N];
    int find(int x){
        if (fa[x]==x)
            return x;
        return fa[x]=find(fa[x]);
    }
    void merge(int x,int y){
        x=find(x),y=find(y);
        if (x==y)
            return;
        fa[x]=y;
    }
}
using namespace DSU;
int nn;
namespace SGT{
    #define lc (x<<1)
    #define rc (x<<1|1)
    #define mid ((l+r)>>1)
    struct SgtL{
        int mx[N<<2],tag[N<<2];
        void build(int x,int l,int r){
            mx[x]=0,tag[x]=0;
            if (l==r)
                return;
            build(lc,l,mid);
            build(rc,mid+1,r);
            mx[x]=max(mx[lc],mx[rc]);
        }
        void pd(int x){
            mx[lc]=max(mx[lc],tag[x]);
            mx[rc]=max(mx[rc],tag[x]);
            tag[lc]=max(tag[lc],tag[x]);
            tag[rc]=max(tag[rc],tag[x]);
            tag[x]=0;
        }
        void modify(int x,int l,int r,int ql,int qr,int k){
            if (ql<=l&&r<=qr){
                tag[x]=max(tag[x],k);
                mx[x]=max(mx[x],k);
                return;
            }
            pd(x);
            if (ql<=mid)
                modify(lc,l,mid,ql,qr,k);
            if (qr>mid)
                modify(rc,mid+1,r,ql,qr,k);
            mx[x]=max(mx[lc],mx[rc]);
        }
        int query(int x,int l,int r,int t){
            if (l==r)
                return mx[x];
            pd(x);
            if (t<=mid)
                return query(lc,l,mid,t);
            return query(rc,mid+1,r,t);
        }
    }fl;
    struct SgtR{
        int mn[N<<2],tag[N<<2];
        void build(int x,int l,int r){
            mn[x]=nn-1,tag[x]=nn-1;
            if (l==r)
                return;
            build(lc,l,mid);
            build(rc,mid+1,r);
            mn[x]=min(mn[lc],mn[rc]);
        }
        void pd(int x){
            mn[lc]=min(mn[lc],tag[x]);
            mn[rc]=min(mn[rc],tag[x]);
            tag[lc]=min(tag[lc],tag[x]);
            tag[rc]=min(tag[rc],tag[x]);
            tag[x]=nn-1;
        }
        void modify(int x,int l,int r,int ql,int qr,int k){
            if (ql<=l&&r<=qr){
                tag[x]=min(tag[x],k);
                mn[x]=min(mn[x],k);
                return;
            }
            pd(x);
            if (ql<=mid)
                modify(lc,l,mid,ql,qr,k);
            if (qr>mid)
                modify(rc,mid+1,r,ql,qr,k);
            mn[x]=min(mn[lc],mn[rc]);
        }
        int query(int x,int l,int r,int t){
            if (l==r)
                return mn[x];
            pd(x);
            if (t<=mid)
                return query(lc,l,mid,t);
            return query(rc,mid+1,r,t);
        }
    }fr;
    #undef mid
}
using namespace SGT;
std::vector<int>perm(int n){
    nn=n;
    p.clear();
    p.resize(n,-1);
    fo(i,0,n)
        fa[i]=i;
    if (Case==9||Case==10){
        //p[0]=0
        qr.clear();
        qr.resize(n,0);
        qr[0]=1;
        fo(i,1,n-1)
            qr[i]=query(0,i);
        int L=0,R=0;
        p[0]=0;
        merge(0,1);
        fo(i,1,n-1){
            if (qr[R]>i){
                int x=find(L);
                p[x]=i;
                merge(x,x+1);
            }
            else{
                int l=R+1,r=n-1;
                while (l<r){
                    int mid=(l+r)>>1;
                    if (qr[mid]>i)
                        r=mid;
                    else l=mid+1;
                }
                R=l,p[l]=i;
                merge(l,l+1);
            }
        }
        return p;
    }
    if (Case==11||Case==12){
        //p 单谷
        int l=0,r=n-1;
        while (l<r){
            int mid=(l+r)>>1;
            if (query(0,mid))
                r=mid;
            else l=mid+1;
        }
        p[l]=0;
        merge(l,l+1);
        int L=l,R=l;
        fo(i,1,n-1){
            if (L>0&&query(L-1,R)>i){
                p[--L]=i;
                merge(L,L+1);
            }
            else{
                p[++R]=i;
                merge(R,R+1);
            }
        }
        return p;
    }
    fl.build(1,0,n-1);
    fr.build(1,0,n-1);
    int l=0,r=n-1;
    while (l<r){
        int mid=(l+r)>>1;
        int x=query(0,mid);
        if (x){
            fr.modify(1,0,n-1,0,x-1,mid);
            if (x!=n)
                fl.modify(1,0,n-1,x,x,mid+1);
            r=mid;
        }
        else l=mid+1;
    }
    p[l]=0;
    merge(l,l+1);
    int L=l,R=l,mex=1;
    fo(i,1,n-1){
        int tl=fl.query(1,0,n-1,i),tr=fr.query(1,0,n-1,i);
        if (L<=tl&&tr<=R){
            int x=find(L);
            p[x]=i;
            merge(x,x+1);
            continue;
        }
        if (!mex){
            if (L>tr||tl>R);
            else mex=query(L,R);
        }
        if (mex>i){
            int x=find(L);
            p[x]=i;
            merge(x,x+1);
        }
        else if (tr<L||query(0,R)>i){
            l=0,r=L-1;
            l=max(l,tl),r=min(r,tr);
            while (l<r){
                int mid=(l+r+1)>>1;
                int x=query(mid,R);
                if (x>i){
                    fl.modify(1,0,n-1,i,x-1,mid);
                    l=mid;
                }
                else r=mid-1;
            }
            p[l]=i,L=l;
            merge(l,l+1);
            mex=0;
        }
        else{
            l=R+1,r=n-1;
            l=max(l,tl),r=min(r,tr);
            while (l<r){
                int mid=(l+r)>>1;
                int x=query(L,mid);
                if (x>i){
                    fr.modify(1,0,n-1,i,x-1,mid);
                    r=mid;
                }
                else l=mid+1;
            }
            p[l]=i,R=l;
            merge(l,l+1);
            mex=0;
        }
    }
    return p;
}