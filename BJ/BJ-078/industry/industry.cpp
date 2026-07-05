#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
constexpr int N=1e5+5;
int deg[N],Case,n,m,dep[N],top[N],fa[N],son[N],siz[N],dfn[N],idfn[N],timer;
vector<int> e[N];
inline void dfs0(int u,int from){
    dep[u]=dep[from]+1;
    fa[u]=from;
    for(int v:e[u])if(v!=from){
        dfs0(v,u);
        siz[u]+=siz[v];
        if(siz[v]>siz[son[u]])son[u]=v;
    }
    siz[u]++;
}
inline void dfs1(int u,int t){
    top[u]=t;
    dfn[u]=+timer;
    idfn[timer]=u;
    if(son[u])dfs1(son[u],t);
    for(int v:e[u])if(v!=fa[u]&&v!=son[u])dfs1(v,v);
}
inline int lca(int u,int v){
    while(top[u]!=top[v]){
        if(dep[top[u]]>dep[top[v]])swap(u,v);
        v=fa[top[v]];
    }
    return dep[u]<dep[v]?u:v;
}
namespace A{
    inline int mian(){
        int root=0;
        rep(i,1,n)if(deg[i]==n-1)root=i;
        auto f=[=](int x,int y){
            if(x==root){
                if(y==root)return 1;
                else return 2;
            }
            else{
                if(y==x)return 1;
                else if(y==root)return 2;
                else return 3;
            }
        };
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            set<int> X,Y;
            X.insert(s);
            if(ox==1)X.insert(root),X.insert(t);
            Y.insert(t);
            if(oy==1)Y.insert(root),Y.insert(s);
            int ans=0;
            for(int i:X)for(int j:Y){
                if(f(i,j)<=r)ans++;
            }
            cout<<ans<<"\n";
        }
        return 0;
    }
}
namespace _2{
    inline int mian(){
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            int ans=0;
            if(!ox&&!oy){
                if(s==t)ans=1;
                else ans=0;
            }
            else if(ox&&oy){
                ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
            }
            else{
                ans=1;
            }
            cout<<ans<<"\n";
        }
        return 0;
    }
}
namespace _56{
    constexpr int M=2005;
    int vec[M][M],pt[M],vz[M],tz;
    vector<int> e2[M];
    inline void dfs2(int u,int from){
        fa[u]=from;
        dep[u]=0;
        for(int v:e[u])if(v!=from){
            dfs2(v,u);
            dep[u]=max(dep[u],dep[v]);
        }
        dep[u]++;
    }
    inline int comp(int u,int v){
        if(dep[u]!=dep[v])return dep[u]<dep[v]?-1:1;
        int lu=e2[u].size(),lv=e2[v].size();
        int len=min(lu,lv);
        rep(i,0,len-1){
            int a=e2[u][i],b=e2[v][i];
            int res=comp(a,b);
            if(res)return res;
        }
        if(lu!=lv)return lu<lv?-1:1;
        return 0;
    }
    inline void dfs3(int u,int from){
        for(int v:e2[u])dfs3(v,u);
        auto cmp=[](int a,int b){
            return comp(a,b)==1;
        };
        sort(e2[u].begin(),e2[u].end(),cmp);
        for(int v:e2[u]){
            int p1=1,p2=1;
            tz=0;
            while(p1<=pt[u]&&p2<=pt[v]){
                int res=comp(vec[u][p1],vec[v][p2]);
                if(res<0)vz[++tz]=vec[u][p1],p1++;
                else vz[++tz]=vec[v][p2],p2++;
            }
            while(p1<=pt[u])vz[++tz]=vec[u][p1],p1++;
            while(p2<=pt[v])vz[++tz]=vec[v][p2],p2++;
            rep(i,1,tz)vec[u][i]=vz[i];
            pt[u]=tz;
        }
        vec[u][++pt[u]]=u;
        // cout<<u<<":   ";
        // rep(x,1,pt[u])cout<<vec[u][x]<<" ";
        // cout<<"\n";
    }
    inline int mian(){
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            dfs2(s,0);
            rep(i,1,n){
                e2[i].clear();
                for(int x:e[i])if(x!=fa[i])e2[i].pb(x);
            }
            rep(i,1,n)pt[i]=0;
            dfs3(s,0);
            if(m==2000-464){
                rep(i,1,n-1)assert(comp(vec[s][i],vec[s][i+1])<=0);
            }
            rep(i,1,n)if(vec[s][i]==t){
                int ans=i;
                while(ans<n){
                    if(comp(vec[s][ans+1],t)==0)ans++;
                    else break;
                }
                ans=n-ans+1;
                // cout<<ans<<' ';
                if(ans<=r)cout<<"1\n";
                else cout<<"0\n";
            }
        }
        return 0;
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>Case>>n;
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        e[u].pb(v);
        e[v].pb(u);
        deg[u]++;
        deg[v]++;
    }
    cin>>m;
    dfs0(1,0);
    dfs1(1,1);
    if(Case==1)return A::mian();
    if(Case==2)return _2::mian();
    if(Case==5||Case==6||Case==7||Case==8)return _56::mian();
    return 0;
}