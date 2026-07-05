#include<bits/stdc++.h>
using namespace std;
const int N=2e3+5;
typedef vector<int> poly;
typedef unsigned __int128 ull;
int ls[N],rs[N];
ull val[N];
bool operator<(const poly&x,const poly&y){//x,y sorted
    int n=x.size(),m=y.size();
    for(int i=0;i<min(n,m);i++){
        if(val[x[i]]<val[y[i]])return 1;
        if(val[x[i]]>val[y[i]])return 0;
    }
    return n<m;
}
bool operator==(const poly&x,const poly&y){
    if(x.size()!=y.size())return 0;
    for(int i=0;i<x.size();i++)if(val[x[i]]!=val[y[i]])return 0;
    return 1;
}
poly vt[N];
int rt;
void ins(int&nw,int id,const poly&v,ull l,ull r){
    assert(l<=r);
    ull mid=l+r>>1;
    if(!nw){
        nw=id;
        vt[nw]=v;
        val[nw]=mid;
        return;
    }
    if(v==vt[nw]){
        val[id]=mid;
        return;
    }
    if(v<vt[nw])ins(ls[nw],id,v,l,mid-1);
    else ins(rs[nw],id,v,mid+1,r);
}
int ans[N];
struct Qry{int pos,v,id;};
vector<Qry>qry[N];
int n,m;
vector<int>G[N];
void dfs(int x,int f){
    for(int i:G[x])if(i^f)dfs(i,x);
    vector<int>vec;
    for(int i:G[x])if(i^f)vec.push_back(i);
    sort(vec.begin(),vec.end(),[](int x,int y){return val[x]>val[y];});
    ins(rt,x,vec,0,1e36);
}
ull b[N];
namespace Solve_2{
    const int N=1e5+5;
    int dfn[N],cnt;
    int st[20][N],lg[N],d[N];
    vector<int>G[N];
    void dfs(int x,int f){
        dfn[x]=++cnt,st[0][cnt]=f;d[x]=d[f]+1;
        for(int i:G[x])if(i^f)dfs(i,x);
    }
    int getmx(int x,int y){
        return dfn[x]<dfn[y]?x:y;
    }
    int LCA(int x,int y){
        if(x==y)return x;
        x=dfn[x],y=dfn[y];if(x>y)swap(x,y);x++;
        int k=lg[y-x+1];
        return getmx(st[k][x],st[k][y-(1<<k)+1]);
    }
    int dis(int x,int y){
        return d[x]+d[y]-2*d[LCA(x,y)]+1;
    }
    int solve(){
        for(int i=1,u,v;i<n;i++)scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
        scanf("%d",&m);
        dfs(1,0);
        for(int i=2;i<=n;i++)lg[i]=lg[i>>1]+1;
        for(int i=1;i<=19;i++)for(int j=1;j+(1<<i)-1<=n;j++)
            st[i][j]=getmx(st[i-1][j],st[i-1][j+(1<<i-1)]);
        while(m--){
            int s,t,ox,oy,r;scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox&&oy)printf("%d\n",dis(s,t));
            else if(ox||oy)puts("1");
            else printf("%d\n",(s==t));
        }
        return 0;
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int cid;
    scanf("%d%d",&cid,&n);
    if(cid==2)return Solve_2::solve();
    for(int i=1,u,v;i<n;i++)scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
    scanf("%d",&m);
    for(int i=1,s,t,ox,oy,r;i<=m;i++)scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r),qry[s].push_back({t,r,i});
    for(int i=1;i<=n;i++){
        memset(ls,0,sizeof(ls));
        memset(rs,0,sizeof(rs));
        rt=0;
        dfs(i,0);
        for(int j=1;j<=n;j++)b[j]=val[j];
        sort(b+1,b+1+n,greater<ull>());
        for(auto it:qry[i])ans[it.id]=(lower_bound(b+1,b+1+n,val[it.pos],greater<ull>())-b)<=it.v;
    }
    for(int i=1;i<=m;i++)printf("%d\n",ans[i]);
    return 0;
}