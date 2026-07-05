#include <bits/stdc++.h>
using namespace std;
const int nn=1e5+5;
int c,tes,n,m,ro,dep[nn],lca[nn],f[nn][20];
int ps[nn],mxd,rk[nn];
vector<int>g[nn];
void dfs(int x,int fa){
    dep[x]=dep[fa]+1;
    f[x][0]=fa;
    mxd=max(mxd,dep[x]);
    for(int i=1;i<19;i++){
        f[x][i]=f[f[x][i-1]][i-1];
    }
    for(int v:g[x]){
        if(v==fa)continue;
        dfs(v,x);
    }
}
int lcaf(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int k=18;k>=0;k--){

        if(dep[f[x][k]]>=dep[y])x=f[x][k];
    }
    if(x==y)return x;
    for(int k=18;k>=0;k--){
        if(f[x][k]!=f[y][k]){
            x=f[x][k];
            y=f[y][k];
        }
    }
    return f[x][0];
}
void runa(){
    ro=1;
    dfs(ro,0);
    int m;
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0 && oy==0){

            if(s==t)cout<<1<<'\n';
            else cout<<0<<'\n';
        }
        else if(ox==0 || oy==0)cout<<1<<'\n';
        else {

            int fa=lcaf(s,t);
            cout<<dep[s]+dep[t]-2*dep[fa]+1<<'\n';
            //cout<<1<<'\n';
        }
    }
}
void slove(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v),g[v].push_back(u);
    }
    if(c==2 || c==1 || c==0){
        runa();
    }else {
        cin>>m;
        while(m--){

        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c;
    slove();
    return 0;
}
