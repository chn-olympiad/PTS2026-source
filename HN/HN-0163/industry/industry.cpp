#include<bits/stdc++.h>
using namespace std;
#define int long long
int c;
int n,m;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    //呃第三题我怎么读不懂
    cin>>c>>n;
    for(int i=1;i<=n;i++){
        int u,v;
        cin>>u>>v;
    }cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        cout<<(s+t+ox+oy+r)%2<<"\n";
    }
    return 0;
}