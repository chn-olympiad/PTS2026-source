#include "starmap.h"
#include<bits/stdc++.h>
#define pb emplace_back
#define pob pop_back
using namespace std;

void init(int c, int t) {
    return;
}
typedef int ll;
ll ans,G[507][507],N,P;
vector<vector<int> > res,cur,tot;
map<ll,ll> pm;
ll toi(void){
    ll res=0;
    for(ll i=1;i<=N;i++){
        for(ll j=i+1;j<=N;j++) res=res*2+G[i][j];
    }
    return res;
}
void op(vector<ll> &ch){
    ll m=ch.size();
    for(ll i=0;i<m;i++){
        for(ll j=i+1;j<m;j++){
            G[ch[i]][ch[j]]^=1;
        }
    }
}
void dfs(ll stp=0){
    ll to=toi();
    if(pm.count(to)) return;
    pm[to]=1;
    if(__builtin_popcount(to)>ans){
        ans=__builtin_popcount(to);
        res=cur;
    }
    if(stp>=P) return;
    for(auto ch:tot){
        cur.pb(ch),op(ch);
        dfs(stp+1);
        cur.pob(),op(ch);
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ans=0,res.clear(),cur.clear(),N=n,P=p;
    for(ll i=1;i<=n;i++)for(ll j=1;j<=n;j++) G[i][j]=0;
    for(ll i=0;i<m;i++) G[u[i]][v[i]]=G[v[i]][u[i]]=1;
    vector<ll> ch;
    for(ll S=0;S<(1<<N);S++){
        if(__builtin_popcount(S)==k){
            ch.clear();
            for(ll i=1;i<=N;i++){
                if(S>>(i-1)&1) ch.pb(i);
            }
            tot.pb(ch);
        }
    }
    dfs();
    /*cout<<ans<<"\n";
    for(auto x:res){
        for(auto y:x) cout<<y<<" ";
        cout<<"\n";
    }*/
    report(ans);
    for(auto x:res) invert(x);
}
