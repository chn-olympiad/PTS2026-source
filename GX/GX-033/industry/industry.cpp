#include<bits/stdc++.h>
using namespace std;
const int N=1e5,W=17;
int cid,n,m,fa[N+5],md[N+5],vis[N+5];
vector<int> g[N+5],son[N+5];
inline int cmpp(int x,int y){
    if(md[x]!=md[y]){
        if(md[x]>md[y]) return 1;
        else return -1;
    }
    int si=min(son[x].size(),son[y].size());
    for(int i=0;i<si;i++){
        int op=cmpp(son[x][i],son[y][i]);
        if(op) return op;
    }
    if(son[x].size()>son[y].size()) return 1;
    else if(son[x].size()<son[y].size()) return -1;
    else return 0;
}
inline bool cmp(int x,int y){
    int op=cmpp(x,y);
    return (op>=0);
}
inline void dfs(int pos){
    md[pos]=0;
    for(int i:g[pos]){
        if(i==fa[pos]) continue;
        son[pos].push_back(i),fa[i]=pos,dfs(i),md[pos]=max(md[pos],md[i]+1);
    }
    sort(son[pos].begin(),son[pos].end(),cmp);
    return;
}
int anc[W+2][N+5],dep[N+5];
inline void pre(int pos,int from){
    anc[0][pos]=from,dep[pos]=dep[from]+1;
    for(int i:g[pos]){
        if(i==from) continue;
        pre(i,pos);
    }
    return;
}
inline int lca(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=W;i>=0;i--){
        if(dep[anc[i][u]]>=dep[v]) u=anc[i][u];
    }
    if(u==v) return u;
    for(int i=W;i>=0;i--){
        if(anc[i][u]!=anc[i][v]) u=anc[i][u],v=anc[i][v];
    }
    return anc[0][u];
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>cid>>n; int u,v,rtp;
    for(int i=1;i<n;i++) cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
    pre(1,0),cin>>m; int s,t,os,ot,rk;
    for(int i=1;i<=n;i++){
        if(g[i].size()==n-1) rtp=i;
    }
    for(int i=1;i<=W;i++){
        for(int j=1;j<=n;j++) anc[i][j]=anc[i-1][anc[i-1][j]];
    }
    for(int o=1;o<=m;o++){
        cin>>s>>t>>os>>ot>>rk,fa[s]=0;
        if(s==t){cout<<1<<"\n"; continue;}
        if(cid==1){
            int ans=0;
            if(s==rtp||t==rtp){
                if(os==0&&ot==0) ans=(rk>=2);
                else if(os==0&&ot==1) ans=1+(rk>=2);
                else if(os==1&&ot==0) ans=1+(rk>=2);
                else ans=2+2*(rk>=2);
            }
            else{
                if(os==0&&ot==0) ans=(rk>=3);
                else if(os==0&&ot==1) ans=1+(rk>=2)+(rk>=3);
                else if(os==1&&ot==0) ans=1+(rk>=2)+(rk>=3);
                else ans=3+4*(rk>=2)+2*(rk>=3);
            }
            cout<<ans<<"\n";
            continue;
        }
        if(cid==2){
            if((os^ot)==1){cout<<1<<"\n"; continue;}
            if(os==0){cout<<(s==t)<<"\n"; continue;}
            int l=lca(s,t); cout<<dep[s]+dep[t]-2*dep[l]+1<<"\n";
            continue;
        }
        dfs(s); int cnt=1;
        for(int i=1;i<=n&&cnt<=rk;i++){
            if(i==t) continue;
            cnt+=(cmpp(i,t)==1);
        }
        cout<<(cnt<=rk)<<"\n";
        for(int i=1;i<=n;i++) son[i].clear();
    }
    return 0;
}