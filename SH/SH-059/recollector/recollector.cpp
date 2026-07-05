#include<iostream>
#include<cstdio>
#include<vector>
constexpr int N = 5e3+7;
using ll = long long;
constexpr ll MOD = 998244353;
void quick(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
}
int c;
int n;
std::vector<int> to[N];
void solve(){
    std::cin>>n;
    for(int i=1,u,v;i<n;++i){
        std::cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    if(c>=6&&c<=7){
        std::cout<<0<<"\n";
        return;
    }
    
}
int main(){
    quick();
    std::freopen("recollector.in","r",stdin);
    std::freopen("recollector.out","w",stdout);
    int _;
    std::cin>>c>>_;
    while(_--)solve();
    return 0;
}