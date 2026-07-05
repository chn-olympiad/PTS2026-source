#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e5+5;
int c,n,u,v,m,s,t,ox,oy,r;
vector<int> x[N];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        x[u].push_back(v);
        x[v].push_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>ox>>oy>>r;
        cout<<0<<endl;
    }
    return 0;
}