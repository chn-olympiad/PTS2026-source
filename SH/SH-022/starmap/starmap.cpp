#include "starmap.h"
#include<bits/stdc++.h>
#define N 501
#define M N*(N-1)/2
using namespace std;
typedef int ll;
ll to[N][N],tot;
vector<int> op[M];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(ll i=1;i<=n;i++)
        for(ll j=1;j<=n;j++) to[i][j]=0;
    for(ll i=0;i<u.size();i++) to[u[i]][v[i]]=to[v[i]][u[i]]=1;
    ll ans=0; tot=0;
    for(ll rt=1;rt<n;rt++){
        ll un=0;
        for(ll vn=rt+1;vn<=n;vn++){
            if(to[1][vn]) continue;
            if(vn==rt) continue;
            if(!un) un=vn;
            else{
                op[++tot].clear();
                op[tot].push_back(un);
                op[tot].push_back(vn);
                op[tot].push_back(rt);
                for(ll j=0;j<op[tot].size();j++)
                    for(ll k=j+1;k<op[tot].size();k++){
                        ll uu=op[tot][j],vv=op[tot][k];
                        to[uu][vv]=to[vv][uu]=1-to[uu][vv];
                    }
                un=0;
            }
        }
        if(un&&to[rt][rt+1]){
            op[++tot].clear();
            op[tot].push_back(un);
            op[tot].push_back((rt+1<=n?rt+1:1));
            op[tot].push_back(rt);
            for(ll j=0;j<op[tot].size();j++)
                for(ll k=j+1;k<op[tot].size();k++){
                    ll uu=op[tot][j],vv=op[tot][k];
                    to[uu][vv]=to[vv][uu]=1-to[uu][vv];
                }
        }
    }
    for(ll un=1;un<=n;un++)
        for(ll vn=un+1;vn<=n;vn++)
            if(to[un][vn]) ans++;
    report(ans);
    for(ll i=1;i<=tot;i++) invert(op[i]);
}
