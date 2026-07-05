#include<bits/stdc++.h>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int,int>;
using pll = pair<ll,ll>;

#define popc __builtin_popcount
#define eb emplace_back
#define ep emplace
#define mp make_pair
#define fi first
#define se second
#define all(x) x.begin(),x.end()
#define ffor(i,l,r) for(int i=(l),_=(r);i<=_;i++)
#define rfor(i,r,l) for(int i=(r),_=(l);i>=_;i--)

random_device rd;
mt19937 rng(rd());

typedef array<int,3> ar3;

constexpr int N=1e5+100;
int n,m;
vector<int> e[N];
int id,st[20][N],dfn[N],fa[N],sz[N],dep[N];
int get(int x,int y){return dfn[x]<dfn[y]?x:y;}
void dfs(int u,int fath){
    st[0][dfn[u]=++id]=(fa[u]=fath);
    for(auto v:e[u])if(v^fath)dep[v]=dep[u]+1,dfs(v,u),sz[u]+=sz[v];
}
int LCA(int u,int v){
    if(u==v)return u;
    if((u=dfn[u])>(v=dfn[v]))swap(u,v);
    int x=__lg(v-u++);
    return get(st[x][u],st[x][v-(1<<x)+1]);
}
int dis(int u,int v){return dep[u]+dep[v]-2*dep[LCA(u,v)]+1;}
struct Query{int s,t,ox,oy,r;}qy[N];
namespace sub2{
    void mymain(){
        ffor(i,1,m){
            int s=qy[i].s,t=qy[i].t;
            int ox = qy[i].ox ,oy = qy[i].oy,r=qy[i].r;
            // cout<<s<<' '<<t<<' '<<ox<<' '<<oy<<' '<<r<<'\n';
            if(s==t)cout<<"1\n";
            else if(ox^oy==1)cout<<"1\n";
            else if(ox==0&&oy==0)cout<<"0\n";
            else cout<<dis(s,t)<<'\n';
        }
    }
}
namespace sub{
    const int inf = 1e9;
    int mxd[N],dep[N];
    void dfs(int u,int fath){
        fa[u]=fath,mxd[u]=1;
        for(auto v:e[u])
            if(v^fath)dep[v]=dep[u]+1,dfs(v,u),mxd[u]=max(mxd[u],mxd[v]+1);
    }
    void calc(int u,int x,vector<int>&vec){
        if(e[u].size()==1)return void(vec.eb(dep[u]-x));
        for(auto v:e[u])if(v!=fa[u])calc(v,x,vec);
    }
    void mymain(){
        ffor(T,1,m){
            int s=qy[T].s,t=qy[T].t;
            int ox = qy[T].ox ,oy = qy[T].oy,r=qy[T].r;
            ffor(i,1,n)dep[i]=fa[i]=mxd[i]=0;
            dfs(s,0);
            ffor(i,1,n)sort(all(e[i]),[&](int x,int y){return mxd[x]>mxd[y];});
            vector<int>op ,tmp;
            int rk=1;
            calc(t,dep[t],op);
            ffor(i,1,n)if(i!=t){
                if(mxd[i]>mxd[t])rk++;
                if(mxd[i]==mxd[t]){
                    calc(i,dep[i],tmp);
                    if(tmp>op)rk++;
                }
            }
            cout<<(rk<=r)<<'\n';
        }
    }
}
int main(){
    cin.tie(0)->ios::sync_with_stdio(0);
    #ifndef mydebug
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    #endif
    int c;
    cin>>c;
    cin>>n;
    ffor(i,2,n){
        int u,v;
        cin>>u>>v;
        e[u].eb(v),e[v].eb(u);
    }
    dfs(1,0);
    for(int i=1;(1<<i)<=id;i++)
        for(int j=1;j+(1<<i)-1<=id;j++)
            st[i][j]=get(st[i-1][j],st[i-1][j+(1<<i-1)]);
    cin>>m;
    ffor(i,1,m)cin>>qy[i].s>>qy[i].t>>qy[i].ox>>qy[i].oy>>qy[i].r;
    if((c==2))sub2::mymain();
    else sub::mymain();
    return 0;
}
//industry.cpp
//g++ -O2 industry.cpp -o industry -Wall -Wextra -fsanitize=address,leak,undefined -Dmydebug -std=gnu++14 && time ./industry < industry.in > industry.out
//g++ -O2 industry.cpp -o industry -Wall -Wextra -std=gnu++14 && time ./industry
//diff industry.out industry.ans -b -q