#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(int)(b);i++)
#define per(i,a,b) for(int i=(a);i>=(int)(b);i--)
#define all(v) v.begin(),v.end()
#define mkp make_pair
#define fi first
#define se second
#define pb emplace_back
#define lb(x) ((x) & -(x))
#define ffs __builtin_ffsll
#define clz __builtin_clzll
#define ppcnt __builtin_popcountll
#define lg(x) (clz(1)-clz(x))
using namespace std;
const int N=1e5+10;
int n,q;
vector<int>G[N];
int fa[20][N],dep[N],idx,Tin[N],Tout[N];
bool is(int x,int y){return Tin[x]<=Tin[y]&&Tout[x]>=Tout[y];}
void build(int x,int f)
{
    Tin[x]=++idx;
    dep[x]=dep[f]+1;
    fa[0][x]=f;
    rep(i,1,19) fa[i][x]=fa[i-1][fa[i-1][x]];
    for(auto y:G[x]) if(y!=f) build(y,x);
    Tout[x]=++idx;
}
int lca(int u,int v)
{
    if(is(u,v)) return u;
    if(is(v,u)) return v;
    per(i,19,0) if(!is(fa[i][u],v)) u=fa[i][u];
    return fa[0][u];
}
int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)]+1;}
namespace all0
{
    string val[110];
    void dfs(int x,int fa)
    {
        val[x]='(';
        vector<string>  son;
        for(auto y:G[x]) if(y!=fa) dfs(y,x),son.pb(val[y]);
        sort(all(son));
        for(auto y:son) val[x]+=y;
        val[x]+=')';
    }
    void solve()
    {
        cin>>q;
        rep(_,1,q)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            dfs(s,0);
            int tot=0;
            rep(i,1,n) tot+=val[i]<val[t];
            cout<<(tot+1<=r)<<"\n";
        }
    }
}
namespace get1
{
    void solve()
    {
        int rt=1;
        rep(i,2,n) if(G[i].size()>1) rt=i;
        cin>>q;
        rep(_,1,q)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            int tot=0;
            vector<int>X,Y;
            if(ox==0) X.pb(s);
            else X.pb(s),X.pb(t),X.pb(rt);
            if(oy==0)Y.pb(t);
            else Y.pb(s),Y.pb(t),Y.pb(rt);
            sort(all(X)),sort(all(Y));
            X.erase(unique(all(X)),X.end()),Y.erase(unique(all(Y)),Y.end());
            for(auto x:X)
                for(auto y:Y)
                {
                    if(x==rt)
                    {
                        if(y==x) tot+=(r>=1);
                        else tot+=(r>=2);
                    }
                    else if(y==x) tot+=(r>=1);
                    else if(y==rt) tot+=(r>=2);
                    else tot+=(r>=3);
                }
            cout<<tot<<"\n";
        }
    }
};
namespace get2
{
    void solve()
    {
        cin>>q;
        rep(_,1,q)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0) cout<<(s==t)<<"\n";
            else if(ox==0||oy==0) cout<<1<<"\n";
            else cout<<dis(s,t)<<"\n";
        }
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C;
    cin>>C>>n;
    rep(i,2,n)
    {
        int u,v;
        cin>>u>>v;
        G[u].pb(v),G[v].pb(u);
    }
    build(1,0);
    Tout[0]=++idx;
    if(C==1) get1::solve();
    if(C==2) get2::solve();
    if(C>=5&&C<=6) all0::solve();
    return 0;
}
