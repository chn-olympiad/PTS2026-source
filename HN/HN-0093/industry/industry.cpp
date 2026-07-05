#include<bits/stdc++.h>
#define int long long
#define N 100005
using namespace std;
int c,n,m;
vector<int> g[N];
int dep[N],siz[N],son[N],fa[N],top[N],sm[N];
int pos[N];
void dfs1(int u,int fa){
    siz[u]=1,dep[u]=dep[fa]+1; ::fa[u]=fa;
    if(g[u].size()==1) sm[u]=1;
    for(auto x:g[u]){
        if(x==fa) continue;
        dfs1(x,u);
        sm[u]+=sm[x];
        siz[u]+=siz[x];
        if(siz[son[u]]<siz[x]) son[u]=x;
    }
    int mx=0;
    for(auto x:g[u]){
        if(sm[x]>mx) mx=sm[x],pos[u]=x;
    }
}
void dfs2(int u,int tp){
    top[u]=tp;
    if(son[u]) dfs2(son[u],tp);
    for(auto x:g[u]){
        if(x==fa[u]||x==son[u]) continue;
        dfs2(x,x);
    }
}
int lca(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        // x->y
        x=fa[top[x]];
    }
    // cout<<x<<" "<<y<<"\n";
    return dep[x]<dep[y]?x:y;
}
int dis(int x,int y){
    return dep[x]+dep[y]-2*dep[lca(x,y)];
}
// bitset<2005> vis[2005];
// void dfs3(int u,int fa){
//     for(auto x:g[u]){
//         if(x==fa) continue;
//     }
// }
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>n;
    if(c==1){
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        int rt=0;
        for(int i=1;i<=n;i++) if(g[i].size()==n-1){rt=i;break;}
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(s==t) cout<<1<<"\n";
            else if(s!=rt&&t!=rt){
                if(ox==1&&oy==1){
                    if(r<=1) cout<<3<<"\n";
                    else if(r<=2) cout<<7<<"\n";
                    else cout<<9<<"\n";
                }
                else if(ox+oy==0){
                    if(r<=2) cout<<0<<"\n";
                    else cout<<1<<"\n";
                }
                else{
                    if(r<=1) cout<<1<<"\n";
                    else if(r<=2) cout<<2<<"\n";
                    else cout<<3<<"\n";
                }
            }
            else{
                if(ox==1&&oy==1){
                    if(r<=1) cout<<2<<"\n";
                    else cout<<4<<"\n";
                }
                else if(ox+oy==0){
                    if(r<=1) cout<<0<<"\n";
                    else cout<<1<<"\n";
                }
                else{
                    if(r<=1) cout<<1<<"\n";
                    else cout<<2<<"\n";
                }
                // cout<<"\n";
            }
        }
    }
    else if(c==2){
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs1(1,0);
        dfs2(1,1);
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox+oy==2) cout<<dis(s,t)+1<<"\n";
            else cout<<max(ox,oy)<<"\n";
        } 
    }
    else{
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs1(1,0);
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(pos[s]==t||pos[t]==s) cout<<1<<"\n";
            else cout<<0<<"\n";
        }
    }
}