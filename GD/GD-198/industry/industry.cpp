#include<bits/stdc++.h>
using namespace std;
#define rep(i,s,t) for(ll i=s;i<=t;++i)
#define dep(i,s,t) for(ll i=s;i>=t;--i)
#define endl '\n'
#define pb push_back
#define fst first
#define scd second
#define file(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);

using ll=long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;

const int N=2e5+10;

ll a[N];
vector<int> g[N];
//68pts
//xie bu wan /fn/fn/fn
//case 15~17 solution:
//scan line and huanwei
//lixian xiugai, dui rank wei saomiaoxian
void __solve(){
    int c,n;
    cin>>c>>n;
    rep(i,2,n){
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    // if(c==1){
    //     int rt=0;
    //     rep(i,1,n) if(g[i].size()==n-1) rt=i;
    //     int m;cin>>m;
    //     while(m--){
    //         int s,t,x,y,r;
    //         cin>>s>>t>>x>>y>>r;
    //         if(x&&y){
    //             if(r==n-1){

    // }
}
int main(){
#ifndef DEBUG
    file(industry)
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int t=1;
    //cin>>t;
    while(t--) __solve();
    return 0;
}