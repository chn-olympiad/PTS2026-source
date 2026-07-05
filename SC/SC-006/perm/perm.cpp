// 白鸟过河滩 挥一挥一去不回还

#include"perm.h"
#include<bits/stdc++.h>
#define rep(i,a,b) for(auto i=a;i<b;++i)
using namespace std;
void init(int c,int t){}
vector<int> perm(int n){
    vector<int> pl(n,0),pr(n,n-1);
    // Stage 0
    const auto pos=[&]{
        auto cur=n,r=n-2;
        for(;(~r)&&cur;--r){
            const auto ncur=query(0,r);
            if(ncur!=cur){
                rep(i,ncur+1,cur) pr[i]=min(pr[i],r);
                pl[ncur]=pr[ncur]=r+1;
            }
            cur=ncur;
        }
        if(cur) pl[0]=pr[0]=r+1;
        return r+2;
    }();
    // Stage 1
    [&]{
        auto cur=n;
        rep(l,1,pos+1){
            const auto ncur=query(l,n-1);
            if(ncur!=cur){
                rep(i,ncur+1,cur) pl[i]=max(pl[i],l);
                pl[ncur]=pr[ncur]=l-1;
            }
            cur=ncur;
        }
        rep(i,1,cur) pl[i]=max(pl[i],pos+1);
    }();
    vector<vector<pair<int,int>>> rp(n);
    rep(i,0,n) rp[pl[i]].emplace_back(pr[i],i);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<void>> q;
    vector<int> res(n);
    rep(i,0,n){
        for(auto&x:rp[i]) q.emplace(x);
        const auto[z,w]=q.top();q.pop();
        res[i]=w;
    }
    return res;
}