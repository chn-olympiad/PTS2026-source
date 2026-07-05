#include<bits/stdc++.h>
using namespace std;
#define siz(s) ((int)s.size())
#define pb push_back
#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int> p(n,-1);
    vector<int> f(n+10,-1);
    vector<int> ps;
    int i=1,ls=1e9,l=0,r=0;
    while(i<=n){
        int nw=i>=n?0:query(i,n-1);
        if(nw<ls){
            p[i-1]=nw;ls=nw;
        }
        if(!nw){
            l=r=i-1;
            break;
        }
        i++;
    }
    ls=1e9;
    for(int j=n-2;j>=i-1;j--){
        int nw=query(0,j);
        if(nw<ls){
            p[j+1]=nw;ls=nw;
        }
    }
    for(int i=0;i<n;i++){
        if(p[i]!=-1)f[p[i]]=i;
    }
    f[n]=0;f[n+1]=n-1;ls=0;
    for(int i=1;i<=n+1;i++){
        if(f[i]==-1)continue;
        for(int j=ls+1;j<i;j++){
            // assert(siz(ps));
            p[ps.back()]=j;
            ps.pop_back();
        }
        ls=i;
        while(l>f[i]){
            --l;
            if(p[l]==-1)ps.pb(l);
        }
        while(r<f[i]){
            ++r;
            if(p[r]==-1)ps.pb(r);
        }
    }
    // assert(!siz(ps));
    // for(auto nw:p){
    //     cerr<<nw<<' ';
    // }
    // cerr<<'\n';
    return p;
}
