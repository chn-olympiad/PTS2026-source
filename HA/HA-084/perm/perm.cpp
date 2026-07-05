#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
int gets(int l,int r){
    l--;r--;
    return query(l,r);
}
const int N=3e4+5;
int f[N],g[N],rs[N];
int sol(int l,int r){
    return min(f[r],g[l]);
}
vector<int> perm(int n) {
    f[n]=n;
    int x=1;
    for(int i=n-1;i>=1;i--){
        f[i]=gets(1,i);
        if(!f[i]){
            x=i+1;
            break;
        }
    }
    rs[x]=0;
    g[1]=n;
    for(int i=2;i<x;i++)g[i]=gets(i,n);
    g[x]=gets(x,n);
    int l=x,r=x;
    vector<int>jl;
    while(r-l+1<n){
        if(sol(1,r)>sol(l,r)){
            int lst=sol(l,r);
            l--;
            int nw=sol(l,r);
            if(lst<nw){
                for(int i=lst+1;i<nw;i++)rs[jl.back()]=i,jl.pop_back();
                rs[l]=lst;
            }else jl.push_back(l);
        }else{
            int lst=sol(l,r);
            r++;
            int nw=sol(l,r);
            if(lst<nw){
                for(int i=lst+1;i<nw;i++)rs[jl.back()]=i,jl.pop_back();
                rs[r]=lst;
            }else jl.push_back(r);
        }
    }
    vector<int>rr;
    for(int i=1;i<=n;i++)rr.push_back(rs[i]);
    return rr;
}