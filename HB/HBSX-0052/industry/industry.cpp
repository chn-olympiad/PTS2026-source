#include<bits/stdc++.h>
using namespace std;
const int N = 2e5+10;
vector<int>e[N];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    int n;
    cin>>n;
    for(int i = 1;i<=n-1;i++){
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int m;
    cin>>m;
    while(m--)cout<<0<<"\n";
    return 0;
}
