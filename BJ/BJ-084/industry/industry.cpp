#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=1e5+10;
int c,n,q,u,v;
int s,t,ox,oy,r,deg[MAXN];
vector<int> adj[MAXN];
bool vis[MAXN];
int fa[MAXN][20],dep[MAXN];
void dfs(int u){
    vis[u]=1;
    for(int v:adj[u]){
        if(vis[v]) continue;
        dep[v]=dep[u]+1;
        fa[v][0]=u;
        dfs(v);
    }
    vis[u]=0;
}
int lca(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=19;i>=0;i--){
        if(dep[v]<=dep[fa[u][i]]) u=fa[u][i];
    }
    if(u==v) return u;
    for(int i=19;i>=0;i--){
        if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
    }
    return fa[u][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++;deg[v]++;
    }
    if(c==1){
        int rt=0;
        for(int i=1;i<=n;i++){
            if(deg[i]>deg[rt]) rt=i;
        }
        cin>>q;
        while(q--){
            cin>>s>>t>>ox>>oy>>r;
            int v1=0,v2=0,v3=0;
            if(ox&&oy){
                if(s==t){
                    v1=1;
                }
                else if(s==rt||t==rt){
                    v1=2,v2=2;
                }
                else{
                    v1=3,v2=4,v3=2;
                }
            }
            else if(ox||oy){
                if(s==t){
                    v1=1;
                }
                else if(s==rt||t==rt){
                    v1=1,v2=1;
                }
                else{
                    v1=1,v2=1,v3=1;
                }
            }
            else{
                if(s==t){
                    v1=1;
                }
                else if(s==rt||t==rt){
                    v2=1;
                }
                else{
                    v3=1;
                }
            }
            if(r==1){
                cout<<v1<<'\n';
            }
            else if(r==2){
                cout<<v1+v2<<'\n';
            }
            else{
                cout<<v1+v2+v3<<'\n';
            }
        }
    }
    if(c==2){
        dep[1]=1;
        dfs(1);
        for(int j=1;j<=19;j++){
            for(int i=1;i<=n;i++){
                fa[i][j]=fa[fa[i][j-1]][j-1];
            }
        }
        cin>>q;
        while(q--){
            cin>>s>>t>>ox>>oy>>r;
            if(ox&&oy){
                int l=lca(s,t);
                cout<<dep[s]+dep[t]-2*dep[l]+1<<'\n';
            }
            else if(ox||oy||s==t) cout<<1<<'\n';
            else cout<<0<<'\n';
        }
    }
    return 0;
}
