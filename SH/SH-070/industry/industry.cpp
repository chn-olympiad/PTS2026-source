#include<bits/stdc++.h>
#define N 100010
using namespace std;
int c,n;
vector<int> e[N];
int m,s,t,ox,oy,r;
int vis[N];
namespace A{
    int cent;
    int f(int u,int v){
        if(u==cent) return (v==u?1:2);
        else{
            if(v==u) return 1;
            if(v==cent) return 2;
            return 3;
        }
    }
    int a[4],b[4];
}
namespace B{
    int fa[N][30],dep[N];
    void dfs(int u){
        dep[u] = dep[fa[u][0]]+1;
        for(int i = 1;i <= 20;i++){
            fa[u][i] = fa[fa[u][i-1]][i-1];
        }
        for(auto v : e[u]){
            if(v==fa[u][0]) continue;
            fa[v][0] = u;
            dfs(v);
        }
    }
    int dis(int u,int v){
        int U = u,V = v;
        if(dep[u]<dep[v]) swap(u,v);
        for(int i = 20;i >= 0;i--){
            if(dep[fa[u][i]]>=dep[v]&&fa[u][i]!=0) u = fa[u][i];
        }
        for(int i = 20;i >= 0;i--){
            if(fa[u][i]!=fa[v][i]) u = fa[u][i],v = fa[v][i];
        }
        int lca = 0;
        if(u==v) lca = u;
        lca = fa[u][0];
        return dep[U]+dep[V]-2*dep[lca];
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    if(c==1){
        using namespace A;
        cent = 0;
        cin>>n;
        for(int i = 1;i < n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        for(int i = 1;i <= n;i++){
            if(e[i].size()==n-1) cent = i;
        }
        cin>>m;
        for(int i = 1;i <= m;i++){
            cin>>s>>t>>ox>>oy>>r;
            int n1 = 1,n2 = 1,ans = 0;
            if(ox==0){
                a[0] = s;
            }
            else{
                if(s==t) a[0] = s;
                else if(s==cent||t==cent){
                    a[0] = s,a[0] = t;
                    n1 = 2;
                }
                else{
                    a[0] = s,a[1] = cent,a[2] = t;
                    n1 = 3;
                }
            }
            if(oy==0){
                b[0] = t;
            }
            else{
                if(s==t) b[0] = s;
                else if(s==cent||t==cent){
                    b[0] = s,b[0] = t;
                    n2 = 2;
                }
                else{
                    b[0] = s,b[1] = cent,b[2] = t;
                    n2 = 3;
                }
            }
            for(int i = 0;i < n1;i++){
                for(int j = 0;j < n2;j++){
                    if(f(a[i],b[j])<=r) ans++;
                }
            }
            cout<<ans<<'\n';
        }
    }

    if(c==2){
        using namespace B;
        cin>>n;
        for(int i = 1;i < n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1);
        cin>>m;
        for(int i = 1;i <= m;i++){
            cin>>s>>t>>ox>>oy>>r;
            int ans = 0;
            if(ox==0&&oy==0){
                if(s==t) ans++;
            }
            else if(ox==0||oy==0) ans = 1;
            else{
                ans = dis(s,t)+1;
            }
            cout<<ans<<'\n';
        }
    }
    return 0;
}
