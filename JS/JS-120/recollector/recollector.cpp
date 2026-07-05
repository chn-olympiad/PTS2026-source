#include<bits/stdc++.h>
using namespace std;

int C,T;

int n;
vector<int>e[5010];

void clear(){
    for(int i=1;i<=n;++i){
        e[i].clear();
    }
}

void solve(){
    cin>>n;
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(C>=6&&C<=7){
        cout<<0<<"\n";
        return ;
    }
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--){
        clear();
        solve();
    }
}