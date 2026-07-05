#include<bits/stdc++.h>
#define N 2005
using namespace std;
int cas,n;
vector<int> gv[N];
int f[N][N],fat[N],dep[N];
bool lv[N];
int L[N],R[N],tot;
void dfs(int now,int fa){
    L[now]=++tot;
    fat[now]=fa;
    dep[now]=dep[fa]+1;
    lv[now]=(gv[now].size()==1 and fa);
    for(auto nx:gv[now]) if(nx!=fa) dfs(nx,now);
    R[now]=tot;
}
int comp[N][N];
vector<int> st[N];
bool cmp(int x,int y);
int Cmp(int x,int y){
    if(comp[x][y]!=-2) return comp[x][y];
    if(lv[x] and lv[y]) return 0;
    if(lv[x]) return -1;
    if(lv[y]) return 1;
    vector<int> px,py;
    for(int i=1;i<=n;i++) if(L[i]>=L[x] and L[i]<=R[x]) px.push_back(i);
    for(int i=1;i<=n;i++) if(L[i]>=L[y] and L[i]<=R[y]) py.push_back(i);
    sort(px.begin(),px.end(),cmp);
    sort(py.begin(),py.end(),cmp);
    for(int i=0;i<min(px.size(),py.size());i++){
        int v=Cmp(px[i],py[i]);
        if(v==0) continue;
        return comp[x][y]=v;
    }
    if(px.size()==py.size()) return comp[x][y]=0;
    return comp[x][y]=(px.size()>py.size()?1:-1);
}
bool cmp(int x,int y){
    return Cmp(x,y)>0;
}
int tmp[N];
void solve(int root){
    tot=0;
    // cout<<"root = "<<root<<endl;
    memset(lv,0,sizeof(lv));
    dfs(root,0);
    for(int i=1;i<=n;i++) tmp[i]=i;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) comp[i][j]=-2;
    sort(tmp+1,tmp+n+1,cmp);
    for(int i=1;i<=n;i++) f[root][tmp[i]]=i;
    for(int i=2;i<=n;i++){
        if(Cmp(tmp[i],tmp[i-1])==0){
            f[root][tmp[i]]=f[root][tmp[i-1]];
        }
    }
    // for(int i=1;i<=n;i++) for(int j=1;j<=n;j++){
    //     cout<<i<<" to "<<j<<" = "<<Cmp(i,j)<<endl;
    // }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>cas>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        gv[u].push_back(v);
        gv[v].push_back(u);
    }
    for(int i=1;i<=n;i++) solve(i);
    dfs(1,0);
    int q;
    cin>>q;
    while(q--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vector<int> X,Y;
        if(!ox) X.push_back(s);
        else{
            int u=s,v=t;
            while(u!=v){
                if(dep[u]>dep[v]) X.push_back(u),u=fat[u];
                else X.push_back(v),v=fat[v];
            }
            X.push_back(u);
        }
        if(!oy) Y.push_back(t);
        else{
            int u=s,v=t;
            while(u!=v){
                if(dep[u]>dep[v]) X.push_back(u),u=fat[u];
                else X.push_back(v),v=fat[v];
            }
            X.push_back(u);
        }
        int ans=0;
        for(auto x:X) for(auto y:Y) ans+=(f[x][y]<=r);
        cout<<ans<<'\n';
    }
    return 0;
}