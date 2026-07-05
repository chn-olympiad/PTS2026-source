#include<bits/stdc++.h>
using namespace std;
#define fr first
#define sc second
#define lowbit(x) (x&(-x))
#define pb push_back
#define P pair<int,int>
vector<int> g[100005];
int deg[100005];
int O;
int n;
int f1(int x,int y){
    if(x==y) return 1;
    if(x==O) return 2;
    if(y==O) return 2;
    return 3;
}
void solve1(){
    for(int i=0;i<n;i++) if(deg[i]==n-1) O=i;
    int q;cin>>q;
    //int tim=0;
    while(q--){
        //tim++;
        int s,t,o1,o2,r;
        cin>>s>>t>>o1>>o2>>r;
        s--;t--;
        vector<int> A,B,C;
        C.pb(s);
        if(s!=t) C.pb(t);
        if(s!=O&&t!=O) C.pb(O);
        if(!o1) A.pb(s);
        else A=C;
        if(!o2) B.pb(t);
        else B=C;
        int ans=0;
        for(int i=0;i<A.size();i++) for(int j=0;j<B.size();j++){
            if(f1(A[i],B[j])<=r) ans++;
            //if(tim==265) cout<<A[i]<<" "<<B[j]<<" "<<f1(A[i],B[j])<<" "<<r<<" "<<O<<endl;
        }
        cout<<ans<<'\n';
    }
}
int dep[100005],p[100005][20];
void dfs(int x,int par,int depth){
    p[x][0]=par;dep[x]=depth;
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        if(u==par) continue;
        dfs(u,x,depth+1);
    }
}
int lca(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    for(int j=18;j>=0;j--) if(dep[u]-(1<<j)>=dep[v]) u=p[u][j];
    if(u==v) return u;
    for(int j=18;j>=0;j--) if(p[u][j]!=p[v][j]){
        u=p[u][j];v=p[v][j];
    }
    return p[u][0];
}
void solve2(){
    dfs(0,-1,0);
    for(int j=0;j<18;j++){
        for(int i=0;i<n;i++){
            if(p[i][j]==-1) p[i][j+1]=-1;
            else p[i][j+1]=p[p[i][j]][j];
        }
    }
    int q;cin>>q;
    //int tim=0;
    while(q--){
        //tim++;
        int s,t,o1,o2,r;
        cin>>s>>t>>o1>>o2>>r;
        s--;t--;
        if(s==t){
            cout<<1<<'\n';
            continue;
        }
        if(!o1&&!o2){
            cout<<0<<'\n';
            continue;
        }
        if(!o1||!o2){
            cout<<1<<'\n';
            continue;
        }
        int l=lca(s,t);
        int ans=dep[s]+dep[t]-2*dep[l]+1;
        cout<<ans<<'\n';
    }
}
map<P,int> mp;
int f[12][12];
vector<int> in[12];
void sol(int x,int y){
    for(int i=0;i<in[x].size()&&i<in[y].size();i++){
        int u=in[x][i],v=in[y][i];
        if(!mp.count({u,v})) sol(u,v);
        if(mp[{u,v}]!=1){
            mp[{x,y}]=mp[{u,v}];
            return;
        }
    }
    if(in[x].size()<in[y].size()) mp[{x,y}]=0;
    else if(in[x].size()==in[y].size()) mp[{x,y}]=1;
    else mp[{x,y}]=2;
}
bool cmp(int x,int y){
    if(!mp.count({x,y})) sol(x,y);
    return (mp[{x,y}]==2);
}
void dfs1(int x,int p){
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        if(u==p) continue;
        dfs1(u,x);
        for(int j=0;j<in[u].size();j++) in[x].pb(in[u][j]);
        in[x].pb(u);
    }
    sort(in[x].begin(),in[x].end(),cmp);
}
void check(int x){  //0< 1= 2>
    mp.clear();
    for(int i=0;i<n;i++){
        in[i].clear();
    }
    dfs1(x,-1);
    for(int i=0;i<n;i++){
        f[x][i]=1;
        for(int j=0;j<n;j++){
            if(!mp.count({i,j})) sol(i,j);
            if(mp[{i,j}]==0) f[x][i]++;
        }
    }
}
void solve3(){
    for(int i=0;i<n;i++) check(i);
    int q;cin>>q;
    //int tim=0;
    while(q--){
        //tim++;
        int s,t,o1,o2,r;
        cin>>s>>t>>o1>>o2>>r;
        s--;t--;
        if(f[s][t]<=r) cout<<1<<'\n';
        else cout<<0<<'\n';
    }
}
int w[100005],dpt[100005];
void dfs3(int x,int p){
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        if(u==p) continue;
        dfs3(u,x);
        w[x]=max(w[x],w[u]+1);
    }
}
void dfs4(int x,int p,int depth){
    vector<P> tmp;
    tmp.pb({depth,p});
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        if(u==p) continue;
        tmp.pb({w[u],u});
    }
    sort(tmp.begin(),tmp.end());
    reverse(tmp.begin(),tmp.end());
    dpt[x]=tmp[0].sc;
    for(int i=0;i<g[x].size();i++){
        int u=g[x][i];
        if(u==p) continue;
        int mx;
        if(tmp[0].sc!=u) mx=tmp[0].fr+1;
        else mx=tmp[1].fr+1;
        dfs4(u,x,mx);
    }
}
void solve4(){
    dfs3(0,-1);
    dfs4(0,0,0);
    int q;cin>>q;
    while(q--){
        //tim++;
        int s,t,o1,o2,r;
        cin>>s>>t>>o1>>o2>>r;
        s--;t--;
        if(s==t||t==dpt[s]) cout<<1<<'\n';
        else cout<<0<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;cin>>c;
    cin>>n;
    for(int i=0;i<n-1;i++){
        int u,v;cin>>u>>v;u--;v--;
        g[u].pb(v);g[v].pb(u);
        deg[u]++;deg[v]++;
    }
    if(c==1){
        solve1();
    }
    if(c==2){
        solve2();
    }
    if(c==5||c==6){
        solve3();
    }
    if(c==3||c==4){
        solve4();
    }
    return 0;
}