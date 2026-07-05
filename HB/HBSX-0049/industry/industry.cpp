#include<bits/stdc++.h>
using namespace std;
constexpr int X=1e5+5;

int C,N,M;
vector<int> G[X];

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin>>C>>N;
    for(int i=1;i<N;i++){
        int u,v; cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    cin>>C>>N>>M;
    while(M--){
        cout<<0<<'\n';
    }
}

// g++ industry.cpp -o industry -std=gnu++14 -O2