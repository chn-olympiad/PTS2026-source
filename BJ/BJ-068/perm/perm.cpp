#include<bits/stdc++.h>
#include "perm.h"
const int N=3e4+5;
void init(int c,int t){
    return;
}
struct Tree{
    int tr[N<<2];
    void pushup(int p){
        tr[p]=tr[p<<1]+tr[p<<1|1];
    }
    void build(int p,int l,int r){
        tr[p]=0;
        if(l==r) return;
        int mid=(l+r)>>1;
        build(p<<1,l,mid); build(p<<1|1,mid+1,r);
    }
    void modify(int p,int l,int r,int x,int d){
        if(l==r){
            tr[p]+=d; return;
        }
        int mid=(l+r)>>1;
        if(x<=mid) modify(p<<1,l,mid,x,d);
        else modify(p<<1|1,mid+1,r,x,d);
        pushup(p);
    }
    int que(int p,int l,int r,int ql,int qr){
        if(l>=ql&&r<=qr){
            return tr[p];
        }
        int mid=(l+r)>>1,res=0;
        if(ql<=mid) res+=que(p<<1,l,mid,ql,qr);
        if(qr>mid) res+=que(p<<1|1,mid+1,r,ql,qr);
        return res;
    }
}tt;
std::vector<int> perm(int n){
    std::vector<int> p; p.resize(n); 
    tt.build(1,0,n-1);
    int l=0,r=n-1,pos0=n+1;
    while(l<=r){
        int mid=(l+r)>>1; int val=query(mid,n-1);
        if(val==0){
            pos0=mid; r=mid-1;
        }
        else l=mid+1;
    }
    pos0--;
    int ql=pos0,qr=pos0,mex=1;
    p[pos0]=0; tt.modify(1,0,n-1,pos0,1);
    for(int i=1;i<n;i++){
        if(mex!=i){
            l=ql,r=qr; int pos=0;
            while(l<=r){
                int mid=(l+r)>>1;
                if(tt.que(1,0,n-1,ql,mid)<mid-ql+1){
                    pos=mid; r=mid-1;
                }
                else l=mid+1;
            } 
            p[pos]=i; tt.modify(1,0,n-1,pos,1);
        }
        else{
            int val=query(0,qr); int pos=0;
            if(val!=i){
                while(1){
                    ql--;
                    int val2=query(ql,qr); mex=val2;
                    if(val2!=i) break;
                }
                p[ql]=i; tt.modify(1,0,n-1,ql,1);
            }
            else{
                while(1){ 
                    qr++; int val2=query(ql,qr); mex=val2;
                    if(val2!=i) break;
                }
                p[qr]=i; tt.modify(1,0,n-1,qr,1);
            }
        }
    }
    return p;
}