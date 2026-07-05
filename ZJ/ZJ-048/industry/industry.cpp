#include<bits/stdc++.h>
#define For(i,j,k) for(int i=(j);i<=(k);i++)
#define ForD(i,j,k) for(int i=(j);i>=(k);i--)
#define int long long
#define endl '\n'
using namespace std;
bool Mbe;
namespace BF{
    const int N=2e3+5;
    vector<int> E[N];
    int fa[N][N],dist[N][N];
    vector<int> V[N];
    #define pb emplace_back
    void dfs(int rt,int u){
        dist[rt][u]=1;
        for(int v:E[u]) if(v!=fa[rt][u]){
            fa[rt][v]=u;
            dfs(rt,v);
            dist[rt][u]=max(dist[rt][u],dist[rt][v]+1);
        }
        V[dist[rt][u]].pb(u);
    }
    vector<pair<int,int>> S[N];
    int res[N][N];
    bool cmp(int u,int v){ // u>v
        int sz=min((int)S[u].size(),(int)S[v].size());
        For(i,0,sz-1){
            if(S[u][i]>S[v][i]) return 1;
            if(S[u][i]<S[v][i]) return 0;
        }
        if((int)S[u].size()>(int)S[v].size()) return 1;
        return 0;
    }
    bool Cmp(int x,int y,int pt){
        if(pt>=(int)S[x].size()&&pt>=(int)S[y].size()) return 0;
        if(pt>=(int)S[x].size()) return 1;
        if(pt>=(int)S[y].size()) return 0;
        if(S[x][pt]<S[y][pt]) return 1;
        else return 0;
    }
    void work(int pt,vector<int> V,int rt){
        if(V.empty()) return;
        sort(V.begin(),V.end(),[&](int x,int y){
            if(pt>=(int)S[x].size()&&pt>=(int)S[y].size()) return 0;
            if(pt>=(int)S[x].size()) return 1;
            if(pt>=(int)S[y].size()) return 0;
            if(S[x][pt]<S[y][pt]) return 1;
            else return 0;
        });
        // For(i,1,(int)V.size()-1){
        //     assert(Cmp(V[i],V[i-1],pt)==0);
        // }
        if(pt>=(int)S[V.back()].size()){
            for(int x:V) res[rt][x]+=(int)V.size();
            return;
        }
        vector<int> tmp;
        int cnt=0;
        For(i,0,(int)V.size()-1){
            int x=V[i];
            tmp.pb(x);
            if(i==(int)V.size()-1||Cmp(V[i],V[i+1],pt)){
                for(int y:tmp) res[rt][y]+=cnt;
                cnt+=(int)tmp.size();
                work(pt+1,tmp,rt);
                tmp.clear();
            }
        }
    }
    int sum[N][N];
    void solve(){
        int n; cin>>n;
        For(i,1,n-1){
            int u,v; cin>>u>>v;
            E[u].pb(v),E[v].pb(u);
        }
        For(rt,1,n){
            For(i,1,n) V[i].clear(),S[i].clear();
            dfs(rt,rt);
            For(i,1,n){
                for(int u:V[i]){
                    sort(S[u].begin(),S[u].end());
                    reverse(S[u].begin(),S[u].end());
                }
                work(0,V[i],rt);
                // for(int u:V[i]){
                //     for(int v:V[i]){
                //         if(cmp(v,u));
                //         else res[rt][u]++;
                //     }
                // }
                for(int u:V[i]){
                    if(fa[rt][u]) S[fa[rt][u]].pb(make_pair(dist[rt][u],res[rt][u]));
                }
                sum[rt][i]=(int)V[i].size();
            }
            ForD(i,n,1) sum[rt][i]+=sum[rt][i+1];
        }
        // For(s,1,n) For(t,1,n){
        //     int rk=sum[s][dist[s][t]]-res[s][t]+1;
        //     cerr<<"rank: "<<s<<' '<<t<<' '<<rk<<endl;
        // }
        int m; cin>>m;
        For(i,1,m){
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            static int X[N],Y[N];
            int xlen=0,ylen=0;
            if(ox==0){
                X[++xlen]=s;
            }else{
                int nw=s;
                while(nw){
                    X[++xlen]=nw;
                    nw=fa[t][nw];
                }
            }
            if(oy==0){
                Y[++ylen]=t;
            }else{
                int nw=t;
                while(nw){
                    Y[++ylen]=nw;
                    nw=fa[s][nw];
                }
            }
            int ans=0;
            For(i,1,xlen) For(j,1,ylen){
                int a=X[i],b=Y[j];
                int rk=sum[a][dist[a][b]]-res[a][b]+1;
                if(rk<=r) ans++;
            }
            cout<<ans<<endl;
        }
    }
}
namespace A{
    const int N=1e5+5;
    int deg[N];
    void solve(){
        int n; cin>>n;
        For(i,1,n-1){
            int u,v; cin>>u>>v;
            deg[u]++,deg[v]++;
        }
        int rt=1;
        For(i,2,n) if(deg[i]>deg[rt]) rt=i;
        int m; cin>>m;
        For(i,1,m){
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            // if(i==16) cerr<<s<<' '<<t<<' '<<ox<<' '<<oy<<' '<<r<<endl;
            int X[5],Y[5];
            int lenx=0,leny=0;
            if(ox==0) X[++lenx]=s;
            else{
                X[++lenx]=s;
                if(t!=s){
                    if(s!=rt) X[++lenx]=rt;
                    if(t!=rt) X[++lenx]=t;
                }
            }
            if(oy==0) Y[++leny]=t;
            else{
                Y[++leny]=t;
                if(s!=t){
                    if(t!=rt) Y[++leny]=rt;
                    if(s!=rt) Y[++leny]=s;
                }
            }
            int ans=0;
            For(i,1,lenx) For(j,1,leny){
                int a=X[i],b=Y[j];
                if(a==b){
                    ans++;
                }else{
                    if(a==rt){
                        if(r>=2) ans++;
                    }else if(b==rt){
                        if(r>=2) ans++;
                    }else{
                        if(r>=3) ans++;
                    }
                }
            }
            cout<<ans<<endl;
        }
    }
}
namespace One{
    const int N=1e5+5;
    vector<int> E[N];
    int fa[N],dep[N];
    int tim=0,dfn[N];
    int st[20][N];
    void dfs(int u){
        dep[u]=dep[fa[u]]+1;
        st[0][dfn[u]=++tim]=fa[u];
        for(int v:E[u]) if(v!=fa[u]){
            fa[v]=u;
            dfs(v);
        }
    }
    int get(int x,int y){
        return dfn[x]<dfn[y]?x:y;
    }
    int lca(int u,int v){
        if(u==v) return u;
        u=dfn[u],v=dfn[v];
        if(u>v) swap(u,v);
        int _=__lg(v-u++);
        return get(st[_][u],st[_][v-(1<<_)+1]);
    }
    int dist(int u,int v){
        return dep[u]+dep[v]-(dep[lca(u,v)]<<1)+1;
    }
    void solve(){
        int n; cin>>n;
        For(i,1,n-1){
            int u,v; cin>>u>>v;
            E[u].pb(v),E[v].pb(u);
        }
        dfs(1);
        For(j,1,19) For(i,1,n-(1<<j)+1){
            st[j][i]=get(st[j-1][i],st[j-1][i+(1<<(j-1))]);
        }
        int m; cin>>m;
        For(i,1,m){
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                if(s==t) cout<<1<<endl;
                else cout<<0<<endl;
            }else if(ox==1&&oy==1){
                cout<<dist(s,t)<<endl;
            }else{
                cout<<1<<endl;
            }
        }
    }
}
namespace Two{
    const int N=1e5+5;
    vector<int> E[N];
    #define pb emplace_back
    namespace Rt{
        int fa[N],dist[N];
        vector<int> V[N];
        #define pb emplace_back
        void dfs(int u){
            dist[u]=1;
            for(int v:E[u]) if(v!=fa[u]){
                fa[v]=u;
                dfs(v);
                dist[u]=max(dist[u],dist[v]+1);
            }
            V[dist[u]].pb(u);
        }
        vector<pair<int,int>> S[N];
        int res[N];
        bool cmp(int u,int v){ // u>v
            int sz=min((int)S[u].size(),(int)S[v].size());
            For(i,0,sz-1){
                if(S[u][i]>S[v][i]) return 1;
                if(S[u][i]<S[v][i]) return 0;
            }
            if((int)S[u].size()>(int)S[v].size()) return 1;
            return 0;
        }
        bool Cmp(int x,int y,int pt){
            if(pt>=(int)S[x].size()&&pt>=(int)S[y].size()) return 0;
            if(pt>=(int)S[x].size()) return 1;
            if(pt>=(int)S[y].size()) return 0;
            if(S[x][pt]<S[y][pt]) return 1;
            else return 0;
        }
        void work(int pt,vector<int> V){
            if(V.empty()) return;
            sort(V.begin(),V.end(),[&](int x,int y){
                if(pt>=(int)S[x].size()&&pt>=(int)S[y].size()) return 0;
                if(pt>=(int)S[x].size()) return 1;
                if(pt>=(int)S[y].size()) return 0;
                if(S[x][pt]<S[y][pt]) return 1;
                else return 0;
            });
            // For(i,1,(int)V.size()-1){
            //     assert(Cmp(V[i],V[i-1],pt)==0);
            // }
            if(pt>=(int)S[V.back()].size()){
                for(int x:V) res[x]+=(int)V.size();
                return;
            }
            vector<int> tmp;
            int cnt=0;
            For(i,0,(int)V.size()-1){
                int x=V[i];
                tmp.pb(x);
                if(i==(int)V.size()-1||Cmp(V[i],V[i+1],pt)){
                    for(int y:tmp) res[y]+=cnt;
                    cnt+=(int)tmp.size();
                    work(pt+1,tmp);
                    tmp.clear();
                }
            }
        }
        int sum[N];
    }
    int dis[N];
    void dfs1(int u,int fa=0){
        for(int v:E[u]) if(v!=fa){
            dis[v]=dis[u]+1;
            dfs1(v,u);
        }
    }
    int fa[N],dep[N];
    void dfs0(int u){
        dep[u]=dep[fa[u]]+1;
        for(int v:E[u]) if(v!=fa[u]){
            fa[v]=u;
            dfs0(v);
        }
    }
    int res_nd[N];
    void dfs2(int u){
        for(int v:E[u]) if(v!=res_nd[u]){
            res_nd[v]=u;
            dfs2(v);
        }
    }
    void solve(){
        int n; cin>>n;
        For(i,1,n-1){
            int u,v; cin>>u>>v;
            E[u].pb(v),E[v].pb(u);
        }
        dfs1(1);
        int A=1;
        For(i,1,n) if(dis[i]>dis[A]) A=i;
        dfs1(A);
        int B=1;
        For(i,1,n) if(dis[i]>dis[B]) B=i;
        dfs0(1);
        static int arr0[N],arr1[N];
        int len0=0,len1=0;
        arr0[++len0]=A,arr1[++len1]=B;
        int nw0=A,nw1=B;
        while(nw0!=nw1){
            if(dep[nw0]>=dep[nw1]){
                nw0=fa[nw0];
                arr0[++len0]=nw0;
            }else{
                nw1=fa[nw1];
                arr1[++len1]=nw1;
            }
        }
        static int arr[N];
        For(i,1,len0) arr[i]=arr0[i];
        ForD(i,len1,1) arr[len0+len1-i]=arr1[i];
        int len=len0+len1-1;
        if(len&1){
            dfs2(arr[(len>>1)+1]);
            int rt=arr[(len>>1)+1];
            Rt::dfs(rt);
            For(i,1,n){
                for(int u:Rt::V[i]){
                    sort(Rt::S[u].begin(),Rt::S[u].end());
                    reverse(Rt::S[u].begin(),Rt::S[u].end());
                }
                Rt::work(0,Rt::V[i]);
                for(int u:Rt::V[i]){
                    if(fa[u]) Rt::S[Rt::fa[u]].pb(make_pair(Rt::dist[u],Rt::res[u]));
                }
                Rt::sum[i]=(int)Rt::V[i].size();
            }
            ForD(i,n,1) Rt::sum[i]+=Rt::sum[i+1];
            int m; cin>>m;
            For(i,1,m){
                int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
                if(s==t){
                    cout<<1<<endl;
                }else{
                    if(s!=rt){
                        if(t!=res_nd[s]) cout<<0<<endl;
                        else cout<<1<<endl;
                    }else{
                        int rk=Rt::sum[Rt::dist[t]]-Rt::res[t]+1;
                        if(rk<=r) cout<<1<<endl;
                        else cout<<0<<endl;
                    }
                }
            }
        }else{
            dfs2(arr[len>>1]);
            res_nd[arr[len>>1]]=arr[1+(len>>1)];
            int m; cin>>m;
            For(i,1,m){
                int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
                if(s==t){
                    cout<<1<<endl;
                }else{
                    if(t!=res_nd[s]) cout<<0<<endl;
                    else cout<<1<<endl;
                }
            }
        }
    }
}
void solve(){
    int cid; cin>>cid;
    if(cid==1) A::solve();
    else if(cid==2) One::solve();
    else if(cid>=3&&cid<=4) Two::solve();
    else BF::solve();
}
bool Med;
signed main(){
    fprintf(stderr,"%.3lf MB\n",(&Mbe-&Med)/1048576.0);
    freopen("industry.in","r",stdin), freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0),cout.tie(0);
    int _=1;
    // cin>>_;
    while(_--) solve();
    cerr<<1e3*clock()/CLOCKS_PER_SEC<<" ms\n";
    return 0;
}