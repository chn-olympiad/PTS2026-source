#include<bits/stdc++.h>
#define For(i,il,ir) for(int i=(il);i<=(ir);i++)
#define Rof(i,ir,il) for(int i=(ir);i>=(il);i--)
using namespace std;
const int maxn=1e5+10;

int n,m;
vector<int> ve[maxn];

//solve1
int rt=1;
int f1(int x,int y){
    if(n==2) return x==y?1:2;
    else if(x==rt) return y==rt?1:2;
    else if(x==y) return 1;
    else if(y==rt) return 2;
    else return 3;
}
void solve1()
{
    For(i,2,n) if(ve[i].size()!=1) rt=i;
    // cout<<rt<<endl;
    // int tot=0;
    while(m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);

        // if(++tot==265) cout<<s<<' '<<t<<' '<<ox<<' '<<oy<<' '<<r<<endl;

        vector<int> A,B;
        if(ox==0) A.push_back(s);
        else{
            A.push_back(s); 
            if(s!=t) A.push_back(t);
            if(s!=rt && t!=rt) A.push_back(rt);
        }
        if(oy==0) B.push_back(t);
        else{
            B.push_back(s);
            if(s!=t) B.push_back(t);
            if(s!=rt && t!=rt) B.push_back(rt);
        }

        int ret=0;
        for(int x:A) for(int y:B) if(f1(x,y)<=r) ret++;
        printf("%d\n",ret);
    }
}

int dep[maxn],sz[maxn],son[maxn],pa[maxn];
void dfs1(int u,int fa){
    dep[u]=dep[fa]+1,sz[u]=1,pa[u]=fa;
    for(int v:ve[u]){
        if(v==fa) continue;
        dfs1(v,u),sz[u]+=sz[v];
        if(sz[v]>sz[son[u]]) son[u]=v;
    }
}
int tp[maxn];
void dfs2(int u,int topf){
    tp[u]=topf;
    if(son[u]) dfs2(son[u],topf);
    for(int v:ve[u]) if(v!=pa[u] && v!=son[u]) dfs2(v,v);
}
int lca(int x,int y){
    while(tp[x]!=tp[y]){
        if(dep[tp[x]]>dep[tp[y]]) x=pa[tp[x]];
        else y=pa[tp[y]];
    }
    return dep[x]<dep[y]?x:y;
}
int dis(int x,int y){
    return dep[x]+dep[y]-2*dep[lca(x,y)];
}

void solve2()
{
    dfs1(1,0),dfs2(1,1);
    while(m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);

        if(ox==1 && oy==1){
            printf("%d\n",dis(s,t)+1);   
        }else if(ox==1 || oy==1){
            printf("1\n");
        }else{
            printf("%d\n",(s==t)?1:0);
        }
    }
}

int a[15];
int rk[15][15];
vector<int> sn[16];
int cmpp(int x,int y){ //x>y:1
    for(int i=0;i<sn[x].size() && i<sn[y].size();i++){
        int tmp=cmpp(sn[x][i],sn[y][i]);
        if(tmp) return tmp;
    }
    if(sn[x].size()==sn[y].size()) return 0;
    else if(sn[x].size()<sn[y].size()) return -1;
    return 1;
}
bool cmp(int x,int y){
    return cmpp(x,y)>0;
}
void dfs0(int u,int fa){
    sn[u].clear();
    for(int v:ve[u]){
        if(v==fa) continue;
        sn[u].push_back(v);
        dfs0(v,u);
    }
    sort(sn[u].begin(),sn[u].end(),cmp);
}
void solve3()
{
    for(rt=1;rt<=n;rt++)
    {
        dfs0(rt,0);
        For(i,1,n) a[i]=i;
        sort(a+1,a+1+n,cmp);

        rk[rt][a[1]]=1;
        For(i,2,n) 
            if(cmpp(a[i-1],a[i])==0) rk[rt][a[i]]=rk[rt][a[i-1]];
            else rk[rt][a[i]]=rk[rt][a[i-1]]+1;
    }
    while(m--)
    {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(rk[s][t]<=r) printf("1\n");
        else printf("0\n");
    }
}

signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;scanf("%d",&c);
    scanf("%d",&n);
    For(i,2,n){
        int u,v;scanf("%d%d",&u,&v);
        ve[u].push_back(v);
        ve[v].push_back(u);
    }
    scanf("%d",&m);
    if(c==1) solve1();
    else if(c==2) solve2();
    else if(c==5 || c==6) solve3();
    return 0;
}