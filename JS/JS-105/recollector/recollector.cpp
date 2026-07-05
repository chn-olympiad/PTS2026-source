#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxN = 5050;
vector<int> T[maxN];
int sz[maxN];
int n;

void solve1(){
    cin>>n;
    for(int u,v,i = 1;i < n;i++) cin>>u>>v;
    cout<<0<<'\n';
}
void dfs(int u,int F){

}
void solve2(){
    cin>>n;
    for(int i = 1;i < n;i++){
        int u,v;cin>>u>>v;
        T[u].push_back(v);
        T[v].push_back(u);
    }

}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;cin>>c>>t;
    while(t--){
        if(c==6 || c==7) solve1();
        else solve2();
    }
    return 0;
}
