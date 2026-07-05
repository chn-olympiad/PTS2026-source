#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
const ll M = 5009;
ll ksm(ll a, ll b){
    ll res = 1;
    while(b){
        if(b%2) res = (res * a) % MOD;
        b/=2;
        a = (a * a) % MOD;
    }
    return res;
}
ll c, t, n;
vector<ll> to[M];
ll fa[M]; 
ll depth[M];
void solveConstraintA(){
    cin >> n;
    ll tmp1, tmp2;
    for(ll i = 1;i<n;i++){
        cin >> tmp1 >> tmp2;
    }
    cout<<0<<"\n";
}
// void dfs(ll cur,ll dep){
//     depth[cur] = dep;
//     for(ll i = 0;i<to[cur].size();i++){
//         ll point = to[cur][i];
//         if(point==fa[cur]) continue;
//         fa[point] = cur;
//         dfs(point, dep+1);
//     }
// }
// void dfs2(ll cur){
//     for(ll i = 1;i<to[cur].size();i++){

//     }
// }
// void solve12(){
//     cin >> n;
//     for(ll i = 0;i<M;i++){
//         to[i].clear();
//     }
//     memset(fa,0,sizeof(fa));
//     memset(depth,0,sizeof(depth));
//     for(ll i = 1;i<n;i++){
//         ll u, v;
//         cin >> u >> v;
//         to[u].push_back(v);
//         to[v].push_back(u);
//     }
//     dfs(1, 1);
    
// }
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin >> c >> t;
    if(c==6 || c==7){
        while(t--){
            solveConstraintA();
        }
        return 0;
    }
    // if(c==1 || c==2){
    //     while(t--){
    //         solve12();
    //     }
    //     return 0;
    // }
    return 0;
}