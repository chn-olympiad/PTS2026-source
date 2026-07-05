#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int N = 2e3+3;
const int C = 1e5+5;

int _,n,fz[C],m;
vector<int> g[C];
int rk[N][N],S,in[N];

bool chk(int x,int y){
    vector<int> vx,vy;
    int lx=g[x].size()-(fz[x]!=0);
    int ly=g[y].size()-(fz[y]!=0);
    int mn=min(lx,ly);
    for (auto z : g[x]){
        if (vx.size()==mn) break;
        if (z!=fz[x]) vx.push_back(rk[S][z]);
    }
    for (auto z : g[y]){
        if (vy.size()==mn) break;
        if (z!=fz[y]) vy.push_back(rk[S][z]);
    }
    for (int i=0; i<mn; i++){
        if (vx[i]!=vy[i]) return vx[i]<vy[i];
    }
    return lx<ly;
}

struct node {
    int u;
    bool operator < (const node &x) const {
        return chk(u,x.u);
    }
    bool operator > (const node &x) const {
        return chk(x.u,u);
    }
    bool operator == (const node &x) const {
        return !chk(u,x.u) && !chk(x.u,u);
    }
};

priority_queue<node,vector<node>,greater<node> > q;

node nnd(int x){
    node u; u.u=x;
    return u;
}

void dfs(int u,int fa){
    fz[u]=fa;
    if (fa && g[u].size()==1){
        q.push(nnd(u));
    }
    for (auto v : g[u]){
        if (v^fa) dfs(v,u),in[u]++;
    }
}

bool cmp(int x,int y){
    return rk[S][x]>rk[S][y];
}

void sol(int u){
    for (int i=1; i<=n; i++) in[i]=0;
    dfs(u,0);
    node lst;
    int cnt=0;
    S=u;
    while (q.size()){
        auto x=q.top();
        q.pop();
        int RK=cnt+1;
        if (cnt && lst==x) RK--;
        lst=x;
        cnt=RK;
        rk[S][x.u]=RK;
        in[fz[x.u]]--;
        if (!in[fz[x.u]]){
            int y=fz[x.u];
            sort(g[y].begin(),g[y].end(),cmp);
            q.push(nnd(fz[x.u]));
        }
    }
}

int f[N][N],cnt[N];

int dep[C],ff[C][20];

void dfs1(int u,int fa){
    ff[u][0]=fa;
    for (int i=1; i<20; i++){
        ff[u][i]=ff[ff[u][i-1]][i-1];
    }
    if (fa) dep[u]=dep[fa]+1;
    for (auto v : g[u]){
        if (v^fa) dfs1(v,u);
    }
}

int lca(int u,int v){
    if (dep[u]<dep[v]) swap(u,v);
    int dif=dep[u]-dep[v];
    for (int i=0; i<20; i++){
        if (dif>>i&1) u=ff[u][i];
    }
    if (u==v) return u;
    for (int i=19; i>=0; i--){
        if (ff[u][i]^ff[v][i]) u=ff[u][i],v=ff[v][i];
    }
    return ff[u][0];
}

int dis(int u,int v){
    return dep[u]+dep[v]-2*dep[lca(u,v)];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>_>>n;
    for (int i=1; i<n; i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if (n<=2000){
        for (int i=1; i<=n; i++){
            sol(i);
        }
        for (int i=1; i<=n; i++){
            for (int j=1; j<=n; j++){
                cnt[j]=0;
            }
            for (int j=1; j<=n; j++){
                cnt[rk[i][j]]++;
            }
            for (int j=1; j<=n; j++){
                cnt[j]+=cnt[j-1];
            }
            for (int j=1; j<=n; j++){
                f[i][j]=n-cnt[rk[i][j]]+1;
            }
        }
    }
    dfs1(1,0);
    cin>>m;
    while (m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if (!ox && !oy && n<=2000){
            if (f[s][t]<=r){
                cout<<1<<"\n";
            }
            else cout<<"0\n";
        }
        else{
            if (r==1){
                if (!ox && !oy) cout<<(s==t)<<"\n";
                else if (ox && !oy) cout<<1<<"\n";
                else if (!ox && oy) cout<<"1\n";
                else cout<<dis(s,t)+1<<"\n";
            }
        }
    }
    return 0;
}

/*
- x,y,n,m
- open the warnings
- memory limit and array bounds
*/