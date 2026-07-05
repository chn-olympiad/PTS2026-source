#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define ll long long
#define rst(a,x) memset(a,x,sizeof(a))
#define cmin(a,b) a=min(a,b)
#define cmax(a,b) a=max(a,b)
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&-(x))
#define pb push_back
#define btp __builtin_popcount

using namespace std;

namespace sol1{
    const int N(2005);
    int n,deg[N],fa[N],rk[N][N],tmp[N],cnt[N];
    vector <int> G[N],vec[N];
    void dfs(int u,int f){
        deg[u]=0;fa[u]=f;
        for(int v:G[u]){
            if(v==f) continue;
            deg[u]++;
            dfs(v,u);
        }
    }
    void topo(int rt){
        #define pvi pair<vector <int>,int>
        priority_queue <pvi,vector <pvi>,greater<pvi> > Q;
        vector <int> lst;
        for(int i=1;i<=n;i++){
            vec[i].clear();
            if(!deg[i]){
                Q.push({vec[i],i});
            }
        }
        int tot=0;
        while(!Q.empty()){
            int u=Q.top().second;Q.pop();
            if(vec[u]!=lst){
                lst=vec[u];
                tot++;
            }
            tmp[u]=tot;
            cnt[tot]++;
            if(u==rt) break;
            vec[fa[u]].pb(tmp[u]);
            if(vec[fa[u]].size()==deg[fa[u]]){
                sort(vec[fa[u]].begin(),vec[fa[u]].end(),[&](int x,int y){return x>y;});
                Q.push({vec[fa[u]],fa[u]});
            }
        }
        for(int i=tot;i;i--){
            cnt[i]+=cnt[i+1];
        }
        // for(int i=1;i<=n;i++) cerr<<tmp[i]<<' ';cerr<<'\n';
        for(int i=1;i<=n;i++) rk[rt][i]=cnt[tmp[i]+1]+1;
        for(int i=1;i<=tot;i++) cnt[i]=0;
        #undef pvi
    }
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            // cerr<<u<<' '<<v<<'\n';
            G[u].pb(v);
            G[v].pb(u);
        }
        for(int i=1;i<=n;i++){
            dfs(i,0);
            topo(i);
        }
        int m;cin>>m;
        while(m--){
            int u,v,ox,oy,w;cin>>u>>v>>ox>>oy>>w;
            // cout<<rk[u][v]<<'\n';
            cout<<(rk[u][v]<=w)<<'\n';
        }
    }
}

namespace sol2{
    const int N(1e5+5);
    int n,fa[N],sz[N],son[N],tp[N],dep[N];
    vector <int> G[N];
    void dfs1(int u,int f){
        sz[u]=1;dep[u]=dep[f]+1;fa[u]=f;
        for(int v:G[u]){
            if(v==f) continue;
            dfs1(v,u);
            sz[u]+=sz[v];
            if(sz[son[u]]<sz[v]) son[u]=v;
        }
    }
    void dfs2(int u,int t){
        tp[u]=t;
        if(son[u]) dfs2(son[u],t);
        for(int v:G[u]){
            if(v==fa[u]||v==son[u]) continue;
            dfs2(v,v);
        }
    }
    int LCA(int u,int v){
        while(tp[u]!=tp[v]){
            if(dep[tp[u]]>dep[tp[v]]) u=fa[tp[u]];
            else v=fa[tp[v]];
        }
        return dep[u]>dep[v]?v:u;
    }
    int dis(int u,int v){
        return dep[u]+dep[v]-dep[LCA(u,v)]*2+1;
    }
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            G[u].pb(v);
            G[v].pb(u);
        }
        dfs1(1,0);dfs2(1,1);
        int m;cin>>m;
        while(m--){
            int u,v,ox,oy,w;
            cin>>u>>v>>ox>>oy>>w;
            if(ox==0&&oy==0){
                cout<<(u==v)<<'\n';
            }else if(ox+oy==1) cout<<1<<'\n';
            else cout<<dis(u,v)<<'\n';
        }
    }
}

namespace sol3{
    const int N(1e5+5);
    int n,rt;
    vector <int> G[N];
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            G[u].pb(v);
            G[v].pb(u);
        }
        for(int i=1;i<=n;i++){
            if(G[i].size()==n-1){
                rt=i;
                break;
            }
        }
        int m;cin>>m;
        while(m--){
            int u,v,ox,oy,w;cin>>u>>v>>ox>>oy>>w;
            vector <int> v1,v2;
            if(u==v){
                cout<<1<<'\n';
                continue;
            }
            if(ox){
                v1.pb(rt);
                if(u!=rt) v1.pb(u);
                if(v!=rt) v1.pb(v);
            }else v1.pb(u);
            if(oy){
                v2.pb(rt);
                if(u!=rt) v2.pb(u);
                if(v!=rt) v2.pb(v); 
            }else v2.pb(v);
            int ans=0;
            for(int x:v1){
                for(int y:v2){
                    if(x==y){
                        ans++;
                    }else if(x==rt){
                        ans+=(w>1);
                    }else if(y==rt){
                        ans+=(w>1);
                    }else{
                        ans+=(w>2);
                    }
                }
            }
            cout<<ans<<'\n';
        }
    }
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int tc;cin>>tc;
    if(5<=tc&&tc<=8) 
    sol1::solve();
    if(tc==2)
    sol2::solve();
    if(tc==1)
    sol3::solve();
    return 0;
}