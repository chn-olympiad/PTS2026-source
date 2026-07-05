#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=1e5+5;
int C,deg[N],n,m,dep[N],f[N][21],lg[N],sz[N],d[N];
int rk[2005][2005];
struct edge{
    int u,v;
}e[N];
vector<int> g[N];
void dfs(int u,int fa){
    f[u][0]=fa; dep[u]=dep[fa]+1;
    for(int i=1;i<=20;i++) f[u][i]=f[f[u][i-1]][i-1];
    for(int v:g[u]){
        if(v==fa) continue;
        dfs(v,u);
    }
}
int lca(int a,int b){
    if(dep[a]<dep[b]) swap(a,b);
    while(dep[a]>dep[b]){
        a=f[a][lg[dep[a]-dep[b]]];
    }
    if(a==b) return a;
    for(int i=20;i>=0;i--){
        if(f[a][i]!=f[b][i]){
            a=f[a][i]; b=f[b][i];
        }
    }
    return f[a][0];
}
int dist(int a,int b){
    int lc=lca(a,b);
    return dep[a]+dep[b]-2*dep[lc];
}
struct node{
    int sz,d; int id;
}h[N];
void dfs0(int u,int fa){
    h[u].sz=1,h[u].d=1;
    for(int v:g[u]){
        if(v==fa) continue;
        dfs0(v,u);
        h[u].sz+=h[v].sz; h[u].d=max(h[u].d,h[v].d+1);
    }
}
bool cmp(node x,node y){
    if(x.sz==y.sz) return x.d>y.d;
    return x.sz>y.sz;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>C; cin>>n;
    for(int i=1;i<n;i++){
        cin>>e[i].u>>e[i].v; g[e[i].u].push_back(e[i].v); g[e[i].v].push_back(e[i].u);
    }
    dfs(1,0);
    cin>>m;
    if(C==1){
        for(int i=1;i<n;i++){
            deg[e[i].u]++; deg[e[i].v]++;
        }
        int x=0;
        for(int i=1;i<=n;i++){
            if(deg[i]==n-1){ x=i; break; }
        }
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r; int com=0;
            if(ox==0&&oy==0){
                    if(s==t) com=1;
                    else com=0;
                }
                else if(ox+oy==1){
                    com=1;
                }
                else{
                    com=dist(s,t)+1;
                }
            if(r==1) {
                cout<<com<<"\n";
                continue;
            }
            //if(i==28) cout<<"!!"<<r<<" "<<s<<" "<<t<<"\n";
            int sz1=1,sz2=1;
            if(ox==1) sz1=dist(s,t)+1;
            if(oy==1) sz2=dist(s,t)+1;
            if(r>=3){
                cout<<sz1*sz2<<"\n";
            }
            else if(r==2){
                int tmp=0,fl=0,fl2=0;
                if((sz1==1&&s==x)||(sz1>1)){
                    tmp+=sz2; fl=1;
                }
                if((sz2==1&&t==x)||(sz2>1)){
                    tmp+=sz1-fl; fl2=1;
                }
                tmp+=com-fl*fl2;
                cout<<tmp<<"\n";
            }
        }
    }
    else if(C==2){
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                if(s==t) cout<<"1\n";
                else cout<<"0\n";
            }
            else if(ox+oy==1){
                cout<<"1\n";
            }
            else{
                cout<<dist(s,t)+1<<"\n";
            }
        }
    }
    else{
        for(int rt=1;rt<=n;rt++){
            for(int i=1;i<=n;i++) h[i].sz=h[i].d=0,h[i].id=i;
            dfs0(rt,0);
            sort(h+1,h+1+n,cmp); int cnt=0;
            for(int i=1;i<=n;i++){
                if(h[i].sz!=h[i-1].sz||h[i].d!=h[i-1].d){
                    ++cnt;
                }
                rk[rt][h[i].id]=cnt;
            }
        }
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
            if(rk[s][t]<=r) cout<<"1\n";
            else cout<<"0\n";
        }
    }
    return 0;
}