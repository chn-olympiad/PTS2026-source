#include<bits/stdc++.h>
#define int long long
#define eb emplace_back
using namespace std;
const int N=5005,P=998244353;
int C,T,n,len[N],inv[N];
int f[N][N],g[N],h[N],o[N],ans[N];
vector<int> e[N];
int qp(int x,int y){
    int res=1;
    for(;y;y>>=1,x=x*x%P)
        if(y&1)res=x*res%P;
    return res;
}void add(int&x,int y){
    if((x+=y)>=P)x-=P;
}void dfs(int u,int fa){
    len[u]=1;int r=1,s=0;
    for(int v:e[u])
        if(v!=fa)dfs(v,u),len[u]=max(len[u],len[v]+1),r=0;
    if(r){f[u][1]=1;return;}
    g[0]=1;
    for(int v:e[u]){
        if(v==fa)continue;
        for(int i=s;i>=0;--i){
            for(int j=1;j<=len[v];++j)
                add(g[i+j],g[i]*f[v][j]%P);
            g[i]=g[i]*f[v][0]%P;
        }
        s+=len[v];
    }for(int v:e[u]){
        if(v==fa)continue;
        int iv=qp(f[v][len[v]],P-2),lv=len[v];
        for(int i=s-lv;i>=0;--i){
            add(h[i],g[i+len[v]]);
            h[i]=h[i]*iv%P;
            for(int j=lv-1;i+j-lv>=0&&j>=0;--j)
                add(h[i+j-lv],P-h[i]*f[v][j]%P);
        }
        // for(int i=0;i<=s-lv;++i){
        //     for(int j=1;j<=lv;++j){
        //         int t=h[i]*f[v][j]%P*j%P*inv[i+j]%P;
        //         add(f[u][j+1],t),add(o[v],t);
        //     }h[i]=0;
        // }
        for(int j=1;j<=lv;++j){
            int t=0;
            for(int i=0;i<=s-lv;++i)
                add(t,h[i]*inv[i+j]%P);
            t=t*f[v][j]%P*j%P;
            add(f[u][j+1],t),add(o[v],t);
        }for(int i=0;i<=s-lv;++i)h[i]=0;
    }for(int i=0;i<=s;++i)g[i]=0;
}void Dfs(int u,int fa){
    add(ans[0],ans[u]);
    for(int v:e[u]){
        if(v==fa)continue;
        ans[v]=(ans[u]+P+1-o[v])%P;
        Dfs(v,u);
    }ans[u]=o[u]=0;
}void solve(){
    cin>>n;
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,e[u].eb(v),e[v].eb(u);
    dfs(1,0),Dfs(1,0);
    cout<<ans[0]<<'\n';
    for(int i=1;i<=n;++i){
        for(int j=0;j<=len[i];++j)
            f[i][j]=0;
        e[i].clear();
    }ans[0]=0;
}signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(int i=0;i<=5000;++i)
        inv[i]=qp(i,P-2);
    for(cin>>C>>T;T;--T)solve();
    return 0;
}