#include<bits/stdc++.h>
using namespace std;
const int N=3e5+5;
vector<int>a[N];
int siz[N];
int n;
void dfs(int x,int ffa){
    siz[x]=1;
    for(auto y:a[x])
        if(y!=ffa){
            dfs(y,x);
            siz[x]+=siz[y];
        }
    return ;
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    int t;cin>>t;
    while(t--){
        int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
        dfs(s,0);
        int ss=0;
        for(auto i:a[s])
            ss=max(ss,siz[i]);
        cout<<(siz[t]==ss)<<"\n";
    }
    return 0;
}
/*
我常常追忆过去
867.7286442200696
*/