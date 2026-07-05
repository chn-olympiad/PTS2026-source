#include "perm.h"

#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(l);i>=(r);--i)
#define repn(i,n) for(int i=0;i<(n);++i)
#define sizc(x) ((int)(x).size())
#define allc(x) (x).begin(),(x).end()
#define fir first
#define sec second

int tc;
void init(int c, int t) {
    tc=c;
    return;
}
std::vector<int> perm(int n) {
    vector<int> ans(n);
    int mn=n,z=n-1;rep(i,0,n-2){
        int v=query(i+1,n-1);
        if(v<mn)mn=ans[i]=v;
        if(v==0){z=i;break;}
    }
    mn=n;per(i,n-1,z+1){
        int v=query(0,i-1);
        if(v<mn)mn=ans[i]=v;
    }
    int l=z,r=z,v=0;vector<int> ep;
    vector<pair<int,int>> vc;
    rep(i,0,n-1)if(ans[i])vc.emplace_back(ans[i],i);
    sort(allc(vc));
    for(auto [val,pos]:vc){
        rep(i,v+1,val-1){
            ans[ep.back()]=i;ep.pop_back();
        }
        if(pos<z){
            rep(i,pos+1,l-1)ep.push_back(i);
            l=pos;
        }else{
            rep(i,r+1,pos-1)ep.push_back(i);
            r=pos;
        }
        v=val;
    }
    rep(i,v+1,n-1){
        ans[ep.back()]=i;ep.pop_back();
    }
    return ans;
}
