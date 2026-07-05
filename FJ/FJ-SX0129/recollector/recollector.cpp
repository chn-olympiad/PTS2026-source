#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int c,t,root,son[5050],fa[5050],depth[5050],Size[5050],sonsz[5050];
bool vis[5050];
vector<int> g[5010];
void dfs1(int u,int f,int dep){
    fa[u]=f;
    Size[u]=1;
    depth[u]=dep+1;
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v==f) continue;
        dfs1(v,u,dep+1);
        Size[u]+=Size[v];
        if(Size[v]>Size[son[u]]) son[u]=v;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        int n;
        long long res=0;
        cin>>n;
        for(int i=1;i<n;i++) g[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs1(1,1,1);
        for(int i=1;i<=n;i++) res=res*Size[i]%mod;
        cout<<res%mod<<endl;
    }
    return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/
