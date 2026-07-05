#include "perm.h"
#include<bits/stdc++.h>
#define pii pair<int,int>
#define X first
#define Y second
#define pb push_back
using namespace std;
int C,T,nm;
void init(int c,int t){
    return C=c,T=t,void();
}
const int N=3e4+5;
namespace TREE{
    #define ls(p) (p<<1)
    #define rs(p) (p<<1|1)
    int mxl[N*4],mir[N*4];
    void build(int p,int l,int r){
        mxl[p]=0,mir[p]=nm-1;
        if(l==r) return ;
        int mid=(l+r)>>1;
        build(ls(p),l,mid),build(rs(p),mid+1,r);
    }
    void change(int p,int x,int y,int xl,int xr,int l,int r){
        if(x<=l&&r<=y) return mxl[p]=max(mxl[p],xl),mir[p]=min(mir[p],xr),void();
        int mid=(l+r)>>1;
        if(x<=mid) change(ls(p),x,y,xl,xr,l,mid);
        if(y>mid) change(rs(p),x,y,xl,xr,mid+1,r);
    }
    pii ask(int p,int d,int l,int r){
        pii w={mxl[p],mir[p]},res;
        if(l==r) return w;
        int mid=(l+r)>>1;
        if(d<=mid) res=ask(ls(p),d,l,mid);
        else res=ask(rs(p),d,mid+1,r);
        w.X=max(res.X,w.X),w.Y=min(w.Y,res.Y);
        return w;
    }
}
vector<pii> ans[N];
int p[N];
unordered_map<int,int> mp;
int ask(int l,int r){
    if(mp.find(l*nm+r)!=mp.end()) return mp[l*nm+r];
    int w=query(l,r);
    if(w!=0) TREE::change(1,1,w-1,l,r,0,nm-1);
    mp[l*nm+r]=w;
    return ans[w].pb({l,r}),w;
}
int fid0(){
    int l=0,r=nm-1;
    while(l<r){
        int mid=(l+r)>>1,w=ask(l,mid);
        if(w>0) r=mid;
        else l=mid+1;
    }
    return l;
}
int nl,nr;
vector<int> h,rs;
int d[N],lrs=0;
void work(int nw,int op){
    if(op==1){
        int l=nr+1,r=nm-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(ask(nl,mid)>nw) r=mid;
            else l=mid+1;
        }
        for(int i=nr+1;i<l;++i) rs.pb(i);
        return nr=p[nw]=l,void();
    }
    int l=0,r=nl-1;
    while(l<r){
        int mid=(l+r+1)>>1;
        if(ask(mid,nr)>nw) l=mid;
        else r=mid-1;
    }
    for(int i=l+1;i<nl;++i) rs.pb(i);
    return nl=p[nw]=l,void();
}
void solve(){
    int nw=1;
    rs.clear();
    lrs=0;
    while(nw<nm){
        pii res=TREE::ask(1,nw,0,nm-1);
        int op=0;
        if(res.Y<=nr||nr==nm-1) op+=1;
        if(res.X>=nl||nl==0) op+=2;
        if(op==0) op=ask(0,nr)>nw?1:2;
        work(nw,op-1);
        ++nw;
        int w=ask(nl,nr);
        while(nw<w){
            p[nw]=rs[lrs],++lrs;
            ++nw;
        }
    }
}
vector<int> perm(int nnnn){
    nm=nnnn;
    mp.clear();
    TREE::build(1,0,nm-1);
    pii yu=TREE::ask(1,1,0,nm-1);
    for(int i=0;i<nm;++i) ans[i].clear(),p[i]=0;
    nl=fid0(),nr=nl;
    p[0]=nl;
    solve();
    h.clear();
    for(int i=0;i<nm;++i) d[p[i]]=i;
    for(int i=0;i<nm;++i) h.pb(d[i]);
    return h;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static