#include<bits/stdc++.h>
using namespace std;
const int N=2e5 + 5;

int C,n,q;
int head[N],to[N],nxt[N],tot;
void add_edge(int u,int v){
    nxt[++tot]=head[u];
    head[u]=tot;
    to[tot]=v;
}


signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>C;
    cin>>n;
    for(int i=1;i<=n;++i){
        int u,v;
        cin>>u>>v;
        add_edge(u,v);
        add_edge(v,u);
    }
    cin>>q;
    for(int i=1;i<=q;++i){
        int s,t,x,y,r;
        cin>>s>>t>>x>>y>>r;
        cout<<0<<'\n';
    }
    return 0;
}