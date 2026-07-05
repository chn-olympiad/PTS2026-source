#include<bits/stdc++.h>
#define ll long long
#define db double
#define ios ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define fi first
#define se second
#define ls u<<1
#define rs u<<1|1
using namespace std;
const int N=100005;
const int mod=1e9+7;
const int inf=0x3f3f3f3f;

int c,n,T;
int f[N][25],dep[N];
vector<int>g[N];

void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    f[u][0]=fa;
    for(auto v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
    return;
}

int lca(int u,int v){
    if(dep[u]>dep[v])swap(u,v);
    for(int i=20;i>=0;i--){
        if(dep[f[u][i]]>=dep[v])u=f[u][i];
    }
    for(int i=20;i>=0;i--){
        if(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
    }
    return f[u][0];
}

ll solve(int s,int t,int ox,int oy,int r){
    if(s==t)ox=oy=0;
    if(c==1){ // ju hua tu:finish
        int root;
        for(int i=1;i<=n;i++){
            if(g[i].size()>1){
                root=i;
                break;
            }
        }
        if(ox==0&&oy==0){
            if(s==root){
                if(t==root)return r>=1;
                else return r>=2;
            }
            else {
                if(t==root)return r>=2;
                else if(s==t)return r>=1;
                else return r>=3;
            }
        }
        if(ox==0&&oy==1){
            if(s==root){
                if(r>=2)return 2;
                if(r>=1)return 1;
            }
            else {
                if(t==root){
                    if(r>=2)return 2;
                    if(r>=1)return 1;
                }
                else {
                    if(r>=3)return 3;
                    if(r>=2)return 2;
                    if(r>=1)return 1;
                }
            }
        }
        if(ox==1){
            if(s==root||t==root){
                if(r>=2)return 2;
                if(r>=1)return 1;
            }
            else {
                if(r>=3)return 3;
                if(r>=2)return 2;
                if(r>=1)return 1;
            }
        }
    }
    if(r==1){ //finish
        if(s==t)return 1;
        if(ox==0&&oy==0)return 0;
        if(ox==1&&oy==1){
            int p=lca(s,t);
            int res=dep[s]+dep[t]-dep[p]*2+1;
            return res;
        }
        else return 1;
    }
    if(ox==0&&oy==0){


    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios;cin>>c>>n;
    int u,v;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dep[1]=0;
    dfs(1,1);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=20;j++){
            f[i][j]=f[f[i][j-1]][j-1];
        }
    }
    cin>>T;
    while(T--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        cout<<solve(s,t,ox,oy,r)<<'\n';
    }
    return 0;
}