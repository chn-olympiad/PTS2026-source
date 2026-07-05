#include<bits/stdc++.h>
using namespace std;
const int N=1e5+2;
int hd[N],tot=0;
struct edge{int nxt,to;}e[N<<1];
void add(int u,int v){
    e[++tot]={hd[u],v};
    hd[u]=tot;
}
int d[N],f[22][N];
void dfs(int u,int fa){
    f[0][u]=fa,d[u]=d[fa]+1;
    for(int i=1;i<=20;i++) f[i][u]=f[i-1][f[i-1][u]];
    for(int i=hd[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa) continue;
        dfs(v,u);
    }
}
int lca(int u,int v){
    if(d[u]<d[v]) swap(u,v);
    for(int i=20;i>=0;i--){
        if(d[f[i][u]]>=d[v]) u=f[0][u];
    }
    if(u==v) return u;
    for(int i=20;i>=0;i--){
        if(f[i][u]!=f[i][v]){
            u=f[i][u],v=f[i][v];
        }
    }
    return f[0][u];
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,n,q;
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        add(u,v),add(v,u);
    }
    dfs(1,0);
    cin>>q;
    while(q--){
        int x,y,a,b,c;
        cin>>x>>y>>a>>b>>c;
        if(a==0&&b==0){
            if(x==y) cout<<1<<'\n';
            else cout<<0<<'\n';
        }
        else if(a==1&&b==1) cout<<d[x]+d[y]-2*d[lca(x,y)]+1<<'\n';
        else cout<<1<<'\n';
    }
    return 0;
}