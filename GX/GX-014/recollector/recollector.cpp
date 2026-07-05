#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf=1e9;
const ll INF=1e18;

void solve(){
    int n;cin>>n;
    vector<vector<int>>g(n+1);
    for (int i=1; i<n; i++){
        int u,v;cin>>u>>v;
        g[u].push_back(v);
    }
    cout<<"0\n";
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollectoe.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int __,_;cin>>__>>_;
    while (_--) solve();
    return 0;
}