#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define db double
#define ios ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define fi first
#define se second
#define ls u<<1
#define rs u<<1|1
using namespace std;
const int N=505;
const int mod=1e9+7;
const int inf=0x3f3f3f3f;

int c,T;

bool g[N][N];

void init(int cc, int tt) {
    c=cc,T=tt;
    return;
}

void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            g[i][j]=0;
        }
    }
    for(int i=0;i<u.size();i++){
        g[u[i]][v[i]]=1;
        g[v[i]][u[i]]=1;
    }
    ll res=n*(n-1)/2;
    ll ans=res-res%k+m%k;
    if(ans>res)ans-=k;
    report(ans);
    return;
}
//     xing chen!!
//     guang gui!!
// ?! Stardust:Ray !?