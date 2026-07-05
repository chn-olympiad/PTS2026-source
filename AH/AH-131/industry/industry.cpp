//您已拒绝对方（小绯）发来的好友申请
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i28 __int128
#define ffor(i,j,k) for(ll i=(j);i<=(k);i++)
#define rfor(i,j,k) for(ll i=(k);i>=(j);i--)
#define max(a,b) ((a>b)?a:b)
#define min(a,b) ((a<b)?a:b)
#define vec vector
#define que queue
#define deq deque
#define pq periorty_queue
#define pb push_back
#define pf push_fronht
#define pob pop_back
#define pof pop_front
#define sta stack
#define gc getchar_unlocked
#define fi first
#define se second
#define fr front
#define ba back
#define __ " "

const int N = 1e5+5;
vec<ll>G[N];
void dfs(int x,int fa){
    for(auto i:G[x]){
        if(i==fa)continue;
        
    }
}
void solve(){
    int n;cin>>n;
    ffor(i,1,n){
        int u,v;
        cin>>u>>v;
        G[u].pb(v);
        G[v].pb(u);
    }
    ffor(i,1,n){

    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,T=1;
    //cin>>T;
    cin>>c;
    while(T--){
        solve();
    }
    return 0;
}