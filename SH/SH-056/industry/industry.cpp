#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define rrep(i,r,l) for(int i=r;i>=l;i--)
#define pb push_back
typedef long long ll;
using namespace std;
int c,n,m;
vector<int>G[100005];
int deg[100005];
namespace s1{
    int rt;
    bool calc(int u,int v,int r){
        if(u==rt){
            if(v==rt){
                return 1<=r;
            }else{
                return 2<=r;
            }
        }else{
            if(v==u){
                return 1<=r;
            }else if(v==rt){
                return 2<=r;
            }else{
                return 3<=r;
            }
        }
    }
    void solve(){
        rep(i,1,n){
            if(deg[i]>1){
                rt=i;
                break;
            }
        }
        while(m--){
            int s,t,x,y,r;
            cin>>s>>t>>x>>y>>r;
            set<int>st;
            st.insert(s);st.insert(t);
            if(s!=t){
                st.insert(rt);
            }
            set<int>S,T;
            if(x==0){
                S.insert(s);
            }else{
                S=st;
            }
            if(y==0){
                T.insert(t);
            }else{
                T=st;
            }
            int ans=0;
            for(int a:S){
                for(int b:T){
                    ans+=calc(a,b,r);
                }
            }
            cout<<ans<<"\n";
        }
    }
}
namespace s2{
    int f[100005][25],dep[100005];
    void dfs(int u){
        dep[u]=dep[f[u][0]]+1;
        for(int v:G[u]){
            if(v!=f[u][0]){
                f[v][0]=u;
                dfs(v);
            }
        }
    }
    int lca(int x,int y){
        if(dep[x]<dep[y]){
            swap(x,y);
        }
        rrep(i,20,0){
            if(dep[f[x][i]]>dep[y]){
                x=f[x][i];
            }
        }
        if(dep[x]!=dep[y]){
            x=f[x][0];
        }
        assert(dep[x]==dep[y]);
        rrep(i,20,0){
            if(f[x][i]!=f[y][i]){
                x=f[x][i];
                y=f[y][i];
            }
        }
        if(x==y){
            return x;
        }
        return f[x][0];
    }
    int dis(int x,int y){
        return dep[x]+dep[y]-2*dep[lca(x,y)];
    }
    void solve(){
        f[1][0]=1;
        dfs(1);
        rep(i,1,22){
            rep(j,1,n){
                f[j][i]=f[f[j][i-1]][i-1];
            }
        }
        while(m--){
            int s,t,x,y,r;
            cin>>s>>t>>x>>y>>r;
            if(x==1&&y==1){
                cout<<dis(s,t)+1<<"\n";
            }else if(x==0&&y==0){
                cout<<(s==t)<<"\n";
            }else{
                cout<<1<<"\n";
            }
        }
    }
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    rep(i,2,n){
        int u,v;
        cin>>u>>v;
        G[u].pb(v);
        G[v].pb(u);
        deg[u]++;
        deg[v]++;
    }
    cin>>m;
    if(c==1){
        s1::solve();
    }else if(c==2){
        s2::solve();
    }else{
        while(m--){
            cout<<0<<endl;
        }
    }
    return 0;
}
