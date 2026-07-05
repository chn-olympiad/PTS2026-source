#include<bits/stdc++.h>
#define eb emplace_back
using namespace std;
const int N=1e5+5,M=2005;
int C,n,m;
int fa[N],dep[N],deps[N];
int dfn[N],st[N][17],cnt;
int sorted[N];
vector<int> e[N];
int get(int x,int y){
    return dfn[x]<dfn[y]?x:y;
}int lca(int u,int v){
    if(u==v)return u;
    if((u=dfn[u])>(v=dfn[v]))swap(u,v);
    int k=__lg(v-u++);
    return get(st[u][k],st[v-(1<<k)+1][k]);
}int rk_ex1(int rt,int x,int y){
    if(x==rt)return 1+(y!=rt);
    return y==x?1:(2+(y!=rt));
}void dfs_lca(int u){
    st[dfn[u]=++cnt][0]=fa[u];
    for(int v:e[u])if(v!=fa[u])
        fa[v]=u,dep[v]=dep[u]+1,dfs_lca(v);
}void ex1(){
    int rt=0;
    for(int i=1;i<=n;++i)
        if(int(e[i].size())==n-1)rt=i;
    for(int s,t,ox,oy,r;m;--m){
        cin>>s>>t>>ox>>oy>>r;int l=lca(s,t);
        vector<int> X,Y;X.clear(),Y.clear();
        X.eb(ox?l:s);Y.eb(oy?l:t);
        for(int u=s,v=t;u!=l||v!=l;){
            if(dep[u]<dep[v])swap(u,v);
            if(ox)X.eb(u);if(oy)Y.eb(u);
            u=fa[u];
        }int res=0;
        for(int x:X)for(int y:Y)
            if(rk_ex1(rt,x,y)<=r)++res;
        cout<<res<<'\n';
    }
}void ex2(){
    for(int s,t,ox,oy,r;m;--m){
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0&&oy==0)cout<<(s==t)<<'\n';
        if(ox==1&&oy==1)cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
        if(ox!=oy)cout<<1<<'\n';
    }
}void dfs_fa(int u){
    deps[u]=dep[u];
    for(int v:e[u])if(v!=fa[u])
        fa[v]=u,dep[v]=dep[u]+1,dfs_fa(v),
        deps[u]=max(deps[u],deps[v]);
}int cmp(int x,int y){
    /*
    1 >
    0 <
    2 ==
    */
    if(x==y)return 2;
    if(deps[x]!=deps[y])return deps[x]>deps[y];
    if(!sorted[x])sorted[x]=1,sort(e[x].begin(),e[x].end(),cmp);
    if(!sorted[y])sorted[y]=1,sort(e[y].begin(),e[y].end(),cmp);
    for(int i=1;i<min(e[x].size(),e[y].size());++i){
        int z=cmp(e[x][i],e[y][i]);
        if(z!=2)return z;
    }if(e[x].size()!=e[y].size())
        return e[x].size()>e[y].size();
    return 2;
}
void solve1(){
    for(int s,t,ox,oy,r;m;--m){
        cin>>s>>t>>ox>>oy>>r;
        int res=0;
        dep[s]=1,fa[s]=0,dfs_fa(s);
        for(int i=1;i<=n;++i)
            sorted[i]=0,deps[i]-=dep[i];
        for(int i=1;i<=n;++i){
            if(cmp(i,t)==1){
                ++res;
            }
        }
        cout<<(res<r)<<'\n';
    }
}signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>n;
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,e[u].eb(v),e[v].eb(u);
    dep[1]=1,dfs_lca(1);
    for(int j=1;j<17;++j)
        for(int i=1;i+(1<<j)-1<=n;++i)
            st[i][j]=get(st[i][j-1],st[i+(1<<j-1)][j-1]);
    cin>>m;
    if(1==C)ex1();
    if(2==C)ex2();
    if(3<=C&&C<=11)solve1();
    return 0;
}