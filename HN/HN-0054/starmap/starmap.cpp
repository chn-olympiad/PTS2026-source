#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;

#define popc __builtin_popcount
#define eb emplace_back
#define ep emplace
#define mp make_pair
#define fi first
#define se second
#define all(x) x.begin(),x.end()
#define ffor(i,l,r) for(int i=(l),_=(r);i<=_;i++)
#define rfor(i,r,l) for(int i=(r),_=(l);i>=_;i--)

random_device rd;
mt19937 rng(rd());
typedef array<int,3> ar3;

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    map<vector<int>,int>buc;
    vector<vector<int>>e(n+1,vector<int>(n+1,0));
    ffor(i,0,m-1)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    ffor(i,1,n)ffor(j,i+1,n)ffor(k,j+1,n){
        int op=e[i][j]+e[j][k]+e[i][k];
        if(op<=1){
            m+=3-op,buc[vector<int>{i,j,k}]^=1;
            e[i][j]^=1,e[j][k]^=1,e[i][k]^=1;
        }
    }
    ffor(i,1,n)ffor(j,i+1,n)ffor(k,j+1,n){
        int op=e[i][j]+e[j][k]+e[i][k];
        if(op<=1){
            m+=3-op,buc[vector<int>{i,j,k}]^=1;
            e[i][j]^=1,e[j][k]^=1,e[i][k]^=1;
        }
    }
    ffor(i,1,n)ffor(j,i+1,n)ffor(k,j+1,n){
        int op=e[i][j]+e[j][k]+e[i][k];
        if(op<=1){
            m+=3-op,buc[vector<int>{i,j,k}]^=1;
            e[i][j]^=1,e[j][k]^=1,e[i][k]^=1;
        }
    }
    report(m);
    // ffor(i,1,n)ffor(j,i+1,n)ffor(k,j+1,n){
    //     vector<int>vec={i,j,k};
    //     if(buc.find(vec)!=buc.end())invert(vec);
    // }
}
