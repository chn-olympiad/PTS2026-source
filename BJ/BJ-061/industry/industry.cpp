#include<bits/stdc++.h>
using namespace std;
int c;
int n,m;
vector<int> V[100005];
int rmp[2005][2005];
vector<int> T[100005];
const int GR=1,LE=2,EQ=3;
int cmp(int x,int y){
    if(x==0&&y==0) return EQ;
    if(y==0) return GR;
    if(x==0) return LE;
    // cerr<<x<<" "<<y<<"\n";
    if(rmp[x][y]!=-1) return rmp[x][y];
    int p=(int)T[x].size(),q=(int)T[y].size();
    for(int i=0;i<min(p,q);i++) if(T[x][i]!=T[y][i]&&cmp(T[x][i],T[y][i])!=EQ) return cmp(T[x][i],T[y][i]);
    if(p==q) return rmp[x][y]=EQ;
    if(p<q) return rmp[x][y]=LE;
    return rmp[x][y]=GR;
}
int r_cmp(int x,int y){
    return cmp(x,y)==GR;
}
int dfn[100005],Idfn[100005],dtot;
void init(int u,int fa){
    Idfn[++dtot]=u;
    dfn[u]=dtot;
    int fl=0;
    for(int v:V[u]){
        if(v==fa) continue;
        init(v,u);
        fl=1;
    }
    if(!fl){
        T[u].push_back(0);
        return;
    }
    int l=dfn[u],r=dtot;
    for(int i=l+1;i<=r;i++){
        int x=Idfn[i];
        T[u].push_back(x);
    }
    sort(T[u].begin(),T[u].end(),r_cmp);
    // cerr<<u<<"\n";
}
int qryrt(int x,int y,int r){
    for(int i=1;i<=n;i++) T[i].clear();
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) rmp[i][j]=-1;
    for(int i=1;i<=n;i++) rmp[i][i]=EQ;
    init(x,0);
    // cout<<"\n---\n";
    // for(int x:T[2]) cout<<x<<" ";
    // cout<<"\n";
    // for(int x:T[3]) cout<<x<<" ";
    // cout<<"\n---\n";
    int rk=1;
    for(int i=1;i<=n;i++) if(cmp(i,y)==GR) rk++;
    return rk<=r;
}
int deg[100005];
int f[100005][21],dep[100005];
void dfs(int u,int fa){
    f[u][0]=fa;
    dep[u]=dep[fa]+1;
    for(int v:V[u]){
        if(v==fa) continue;
        dfs(v,u);
    }
}
int lca(int u,int v){
    if(u==v) return u;
    if(dep[u]<dep[v]) swap(u,v);
    for(int j=20;j>=0;j--){
        if(dep[f[u][j]]>=dep[v]) u=f[u][j];
    }
    if(u==v) return u;
    for(int j=20;j>=0;j--){
        if(f[u][j]!=f[v][j]) u=f[u][j],v=f[v][j];
    }
    return f[u][0];
}
int dis(int u,int v){
    return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
}
struct qry{
    int s,t,ox,oy,r;
}q[100005];
void brute(){
    for(int i=1;i<=m;i++){
        int s=q[i].s,t=q[i].t,r=q[i].r;
        cout<<qryrt(s,t,r)<<"\n";
    }
}
void sub1(){
    for(int i=1;i<=m;i++){
        int s=q[i].s,t=q[i].t,ox=q[i].ox,oy=q[i].oy,r=q[i].r;
        if(ox==1&&oy==1){
            cout<<dis(s,t)<<"\n";
            continue;
        }
        int res=0;
        vector<int> A,B;
        if(ox==1&&s!=t) A.push_back(s),A.push_back(t);
        else A.push_back(s);
        if(oy==1&&s!=t) B.push_back(s),B.push_back(t);
        else B.push_back(t);
        for(int x:A) for(int y:B) if(x==y) res++;
        cout<<res<<"\n";
    }
}
void sub3(){
    int Rt=0;
    for(int i=1;i<=n;i++) if(deg[i]==n-1) Rt=i;
    for(int i=1;i<=m;i++){
        int s=q[i].s,t=q[i].t,ox=q[i].ox,oy=q[i].oy,r=q[i].r;
        vector<int> A,B;
        if(ox==0||s==t) A.push_back(s);
        else{
            if(s==Rt) A.push_back(t);
            else if(t==Rt) A.push_back(s);
            else A.push_back(s),A.push_back(t);
            A.push_back(Rt);
        }
        if(oy==0||s==t) B.push_back(t);
        else{
            if(s==Rt) B.push_back(t);
            else if(t==Rt) B.push_back(s);
            else B.push_back(s),B.push_back(t);
            B.push_back(Rt);
        }
        int cnt=0;
        for(int x:A) for(int y:B){
            int rk=0;
            if(x==Rt){
                if(y==Rt) rk=1;
                else rk=2;
            }else{
                if(x==y) rk=1;
                else if(y==Rt) rk=2;
                else rk=3;
            }
            if(rk<=r) cnt++;
        }
        cout<<cnt<<"\n";
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c;
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        V[u].push_back(v);
        V[v].push_back(u);
        deg[u]++,deg[v]++;
    }
    dfs(1,0);
    for(int j=1;j<=20;j++){
        for(int i=1;i<=n;i++) f[i][j]=f[f[i][j-1]][j-1];
    }
    cin>>m;
    int mxr=0,mxo=0;
    for(int i=1;i<=m;i++){
        cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
        mxr=max(mxr,q[i].r);
        mxo=max(mxo,q[i].ox),mxo=max(mxo,q[i].oy);
    }
    if(n<=10&&m<=10&&mxo==0) brute();
    else if(mxr==1) sub1();
    else sub3();
    return 0;
}