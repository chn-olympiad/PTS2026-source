#include<bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
#define pii pair<int,int>
#define ull unsigned long long
#define rep(x,y,z) for(int x=(y);x<=(z);x++)
#define per(x,y,z) for(int x=(y);x>=(z);x--)
#define eb emplace_back
#define pob pop_back
#define debug(x) (cerr<<"line("<<__LINE__<<") "##x": "<<(x)<<"\n")
/*
g++ a.cpp -o a -Wall -Wextra -Wshadow -Wconversion -gnu=c++14 -address=undefined,address
*/
#define N 100005
int C;
int n,q;
vi g[N];
namespace sub1{
    bool check(){
        return C==1;
    }
    int deg[N];
    int rt;
    int calc(int x,int y){
        if(x==rt){
            if(y==rt){
                return 1;
            }
            return 2;
        }else{
            if(y==rt){
                return 2;
            }
            if(y==x){
                return 1;
            }
            return 3;
        }
    }
    void solve(){
        rep(i,1,n){
            if(g[i].size()==n-1) rt=i;
        }
        rep(iq,1,q){
            int s,t,ox,oy,r;
            int ans=0;
            cin>>s>>t>>ox>>oy>>r;
            vi a,b;
            if(ox){
                a.eb(s);
                if(s!=t) a.eb(t);
                if(s!=rt&&t!=rt){
                    a.eb(rt);
                }
            }else a.eb(s);
            if(oy){
                b.eb(s);
                if(s!=t) b.eb(t);
                if(s!=rt&&t!=rt){
                    b.eb(rt);
                }
            }else b.eb(t);
            for(int i:a){
                for(int j:b){
                    ans+=(calc(i,j)<=r);
                }
            }
            cout<<ans<<"\n";
        }
    }
}
namespace sub2{
    bool check(){
        return C==2;
    } 
    int fa[19][N];
    int dep[N];
    void dfs1(int u,int f){
        fa[0][u]=f;
        dep[u]=dep[f]+1;
        rep(i,1,17){
            // cerr<<"fa["<<i-1
            fa[i][u]=fa[i-1][fa[i-1][u]];
        }
        for(int v:g[u]){
            if(v!=f) dfs1(v,u);
        }
    }
    int lca(int x,int y){
        if(dep[x]<dep[y]) swap(x,y);
        int k=dep[x]-dep[y];
        rep(i,0,17){
            if((k>>i)&1) x=fa[i][x];
        }
        if(x==y) return x;
        per(i,17,0){
            if(fa[i][x]^fa[i][y]) x=fa[i][x],y=fa[i][y];
        }
        return fa[0][x];
    }
    void solve(){
        dfs1(1,0);
        // return;
        rep(iq,1,q){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox&&oy){
                cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
            }else if(ox||oy){
                cout<<"1\n";
            }else{
                cout<<"0\n";
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C>>n;
    rep(i,2,n){
        int u,v;
        cin>>u>>v;
        g[u].eb(v);
        g[v].eb(u);
    }
    cin>>q;
    if(C==1) sub1::solve();
	else sub2::solve(); 
}
