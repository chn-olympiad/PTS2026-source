#include<bits/stdc++.h>
using namespace std;
const int N=1e5;
vector<int> e[N+2];
int s[N+2],t[N+2],ox[N+2],oy[N+2],r[N+2];
int n,m;
void solve1(){
    int rt=0;
    for(int i=1;i<=n;i++) if(e[i].size()==n-1){
        rt=i;
        break;
    }
    for(int i=1;i<=m;i++){
        set<int> X,Y;
        X.insert(s[i]);
        Y.insert(t[i]);
        if(ox[i]){
            X.insert(rt);
            X.insert(t[i]);
        }
        if(oy[i]){
            Y.insert(rt);
            Y.insert(s[i]);
        }
        int ans=0;
        for(int x:X){
            for(int y:Y){
                if(x==y){
                    ans+=(1<=r[i]);
                }
                else if(x==rt||y==rt){
                    ans+=(2<=r[i]);
                }
                else{
                    ans+=(3<=r[i]);
                }
            }
        }
        cout<<ans<<"\n";
    }
}
int siz[N+2],son[N+2],Fa[N+2];
void dfs1(int u,int fa){
    Fa[u]=fa;
    siz[u]=1;
    for(int v:e[u]) if(v!=fa){
        dfs1(v,u);
        siz[u]+=siz[v];
        if(!son[u]||siz[v]>siz[son[u]]){
            son[u]=v;
        }
    }
}
int top[N+2],dep[N+2];
void dfs2(int u,int t){
    dep[u]=dep[Fa[u]]+1;
    top[u]=t;
    if(son[u]) dfs2(son[u],t);
    for(int v:e[u]) if(v!=Fa[u]&&v!=son[u]){
        dfs2(v,v);
    }
}
int lca(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        x=Fa[top[x]];
    }
    if(dep[x]>dep[y]) swap(x,y);
    return x;
}
void solve2(){
    dfs1(1,0);
    dfs2(1,1);
    for(int i=1;i<=m;i++){
        int x=lca(s[i],t[i]);
        if(ox[i]&&oy[i]){
            cout<<dep[s[i]]+dep[t[i]]-2*dep[x]+1<<"\n";
            continue;
        }
        if(!ox[i]&&!oy[i]&&s[i]!=t[i]){
            cout<<"0\n";
            continue;
        }
        cout<<"1\n";
    }
}
vector<int> rk[N+2];
int cmp(int x,int y){//0 x<y 1 x=y 2 x>y
    int len=min(rk[x].size(),rk[y].size());
    for(int i=1;i<len;i++){
        int t=cmp(rk[x][i],rk[y][i]);
        if(t==2) return 2;
        if(t==0) return 0;
    }
    if(rk[x].size()>rk[y].size()) return 2;
    if(rk[x].size()<rk[y].size()) return 0;
    return 1;
}
void dfs(int u,int fa){
    vector<int> temp;
    rk[u].emplace_back(u);
    for(int v:e[u]) if(v!=fa){
        dfs(v,u);
        temp.emplace_back(u);
        for(int i=1,j=0;i<=rk[u].size();i++){
            if(i==rk[u].size()){
                while(j<rk[v].size()){
                    temp.emplace_back(rk[v][j]);
                    j++;
                }
                break;
            }
            while(j<rk[v].size()&&!cmp(rk[u][i],rk[v][j])){
                temp.emplace_back(rk[v][j]);
                j++;
            }
            temp.emplace_back(rk[u][i]);
        }
        swap(temp,rk[u]);
        temp.clear();
    }
}
void solve3(){
    for(int i=1;i<=m;i++){
        dfs(s[i],0);
        int temp=1;
        for(int j=1;j<=n;j++) if(cmp(t[i],j)==0){
            temp++;
        }
        cout<<(temp<=r[i])<<"\n";
        for(int i=1;i<=n;i++) rk[i].clear();
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c;
    cin>>c;
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
    }
    if(c==1){
        solve1();
        return 0;
    }
    else if(c==2){
        solve2();
        return 0;
    }
    else{
        solve3();
        return 0;
    }
    return 0;
}