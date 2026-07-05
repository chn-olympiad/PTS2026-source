#include <bits/stdc++.h>
#define ll long long
#define up(i,a,b) for (int i=(a);i<=(b);i++)
#define down(i,a,b) for (int i=(a);i>=(b);i--)
using namespace std;
const int N=1e5+5;
int n,m;
vector<int> g[N];

namespace solve1{
    int rt;
    int f(int x,int y){
        if (x==y) return 1;
        if (x==rt) return 2;
        if (y==rt) return 2;
        return 3;
    }
    void solve(){
        cin>>n;
        up(i,1,n-1){
            int u,v;cin>>u>>v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        up(i,1,n){
            if (g[i].size()==n-1){
                rt=i;
                break;
            }
        }
        cin>>m;
        while (m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            set<int> x;
            if (s==t) x.insert(s);
            else{
                x.insert(s),x.insert(t);
                if (s!=rt&&t!=rt) x.insert(rt);
            }
            int ans=0;
            for (int S:x){
                if (ox==0&&S!=s) continue;
                for (int T:x){
                    if (oy==0&&T!=t) continue;
                    if (f(S,T)<=r) ans++;
                }
            }
            cout<<ans<<'\n';
        }
    }
}

namespace solve2{

    int dep[N],f[N][25];
    void dfs(int u,int fa){
        dep[u]=dep[fa]+1;
        f[u][0]=fa;
        up(i,1,20) f[u][i]=f[f[u][i-1]][i-1];
        for (int v:g[u]) if (v!=fa) dfs(v,u);
    }
    int lca(int x,int y){
        if (dep[x]<dep[y]) swap(x,y);
        down(i,20,0) if (dep[f[x][i]]>=dep[y]) x=f[x][i];
        if (x==y) return x;
        down(i,20,0) if (f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
        return f[x][0];
    }
    int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)]+1;}

    void solve(){
        cin>>n;
        up(i,1,n-1){
            int u,v;cin>>u>>v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        dfs(1,0);
        cin>>m;
        up(i,1,m){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            if (s==t) cout<<1<<'\n';
            else{
                if (ox&&oy) cout<<dis(s,t)<<'\n';
                else if (ox||oy) cout<<1<<'\n';
                else cout<<0<<'\n';
            }
        }
    }
}


namespace solve3{
    int rk[N],tot;
    void ins(int x){
        up(i,1,n) if (rk[i]>=x) rk[i]++;
        tot++;
    }
    int dfn[N],tim,siz[N],id[N];
    #define L(x) (dfn[x])
    #define R(x) (dfn[x]+siz[x]-1)
    void dfs(int u,int fa){
        dfn[u]=++tim,siz[u]=1,id[tim]=u;
        for (int v:g[u]){
            if (v==fa) continue;
            dfs(v,u);
            siz[u]+=siz[v];
        }
    }
    int cmp(int x,int y){
        if (rk[y]==tot) return 1;//bigger
        multiset<int> s1,s2;
        up(i,L(x)+1,R(x)) s1.insert(rk[id[i]]);
        up(i,L(y)+1,R(y)) s2.insert(rk[id[i]]);
        while (!s1.empty()&&!s2.empty()){
            int a=*s1.begin();s1.erase(s1.begin());
            int b=*s2.begin();s2.erase(s2.begin());
            if (a<b) return 1;//bigger
            else if (a<b) return 1;//smaller
        }
        if (s1.empty()&&s2.empty()) return 0;//equal
        if (s1.empty()) return 2;
        else return 1;
    }
    int f[2005][2005];
    void calc(int rt){
        up(i,1,n) rk[i]=0;
        tim=0;
        dfs(rt,0);
        rk[id[n]]=1;tot=1;
        down(i,n-1,1){
            int u=id[i];
            if (u!=rt&&g[u].size()==1) rk[u]=rk[id[n]];
            else{
                int l=1,r=tot;
                up(j,i+1,n){
                    int v=id[j];
                    int op=cmp(u,v);
                    if (op==0){//equal
                        rk[u]=rk[v];
                        break;
                    }
                    else if (op==1) r=min(r,rk[v]-1);
                    else l=max(l,rk[v]+1);
                }
                if (!rk[u]){
                    assert(l==r+1);
                    ins(l);
                    rk[u]=l;
                }
            }
        }
        up(i,1,n) f[rt][i]=rk[i];
    }


    void solve(){
        cin>>n;
        up(i,1,n-1){
            int u,v;cin>>u>>v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        up(i,1,n) calc(i);
        cin>>m;
        while (m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            if (f[s][t]<=r) cout<<1<<'\n';
            else cout<<0<<'\n';
        }
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c;cin>>c;
    if (c==1) solve1::solve();
    else if (c==2) solve2::solve();
    else solve3::solve();
    return 0;
}
