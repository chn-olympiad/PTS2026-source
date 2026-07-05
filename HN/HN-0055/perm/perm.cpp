#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
bool fA,fB;
void init(int c, int t) {
    fA=fB=0;
    if(c==9||c==10){
        fA=1;
    }
    if(c==11||c==12){
        fB=1;
    }
    return;
}
int bsr(int n,int Lp,int Rp,int k){
    if(Rp==n-1){
        return n;
    }
    int l=Rp+1,r=n-1,mid;
    while(l<=r){
        mid=(l+r)>>1;
        if(query(Lp,mid)>k){
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    return l;
}
int bsl(int n,int Lp,int Rp,int k){
    if(Lp==0){
        return -1;
    }
    int l=0,r=Lp-1,mid;
    while(l<=r){
        mid=(l+r)>>1;
        if(query(mid,Rp)>k){
            l=mid+1;
        }
        else{
            r=mid-1;
        }
    }
    return r;
}
const int N=3e4+5;
int xst[N],stn;
vector<int> perm(int n) {
    vector<int>res;
    res.resize(n);
    if(fA){
        res[0]=0;
        int Rp=0;
        int lstRp;
        stn=0;
        int nxti;
        for(int i=1;i<n;){
            lstRp=Rp;
            ++Rp;
            while(Rp<n&&(nxti=query(0,Rp))==i){
                ++Rp;
            }
            for(int x=lstRp+1;x<Rp;++x){
                xst[++stn]=x;
            }
            res[Rp]=i;
            for(int j=i+1;j<nxti;++j){
                res[xst[stn]]=j;
                --stn;
            }
            i=nxti;
        }
        return res;
    }
    if(fB){
        int Lp,Rp;
        Lp=Rp=bsr(n,0,-1,0);
        res[Lp]=0;
        for(int i=1;i<n;++i){
            if(Lp>0&&query(Lp-1,Rp)>i){
                --Lp;
                res[Lp]=i;
            }
            else{
                ++Rp;
                res[Rp]=i;
            }
        }
        return res;
    }
    int Lp,Rp;
    Lp=Rp=bsr(n,0,-1,0);
    res[Lp]=0;
    int nxti;
    stn=0;
    int pos;
    for(int i=1;i<n;){
        if(query(0,Rp)>i){
            pos=bsl(n,Lp,Rp,i);
            for(int x=pos+1;x<Lp;++x){
                xst[++stn]=x;
            }
            Lp=pos;
            res[Lp]=i;
        }
        else{
            pos=bsr(n,Lp,Rp,i);
            for(int x=Rp+1;x<pos;++x){
                xst[++stn]=x;
            }
            Rp=pos;
            res[Rp]=i;
        }
        nxti=query(Lp,Rp);
        for(int j=i+1;j<nxti;++j){
            res[xst[stn]]=j;
            --stn;
        }
        i=nxti;
    }
    return res;
}