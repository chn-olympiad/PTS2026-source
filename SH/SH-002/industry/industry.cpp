#include<cstdio>
#include<vector>
#include<cstring>
#include<iostream>
#include<algorithm>
using namespace std;
const int N=1e5+9;
int n,deg[N],rt;
vector<int> g[N];
int f(int x,int y){
    if(x==rt){
        if(y==rt) return 1;
        return 2;
    }
    else{
        if(x==y) return 1;
        if(y==rt) return 2;
        return 3;
    }
}
namespace solve1{
    void solve(){
        rt=max_element(deg+1,deg+1+n)-deg;
        int Q; scanf("%d",&Q);
        while(Q--){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            vector<int> a({s}),b({t}),c;
            if(s==t) c.push_back(s);
            else if(s==rt||t==rt) c.push_back(s),c.push_back(t);
            else c.push_back(s),c.push_back(t),c.push_back(rt);
            if(ox) a=c;
            if(oy) b=c;
            int res=0;
            for(int &x:a) for(int &y:b) res+=f(x,y)<=r;
            printf("%d\n",res);
        }
    }
}
namespace solve2{
    int dep[N],dfn[N],timestamp,st[17][N],R[N];
    int get(int x,int y){
        return dfn[x]<dfn[y]?x:y;
    }
    void dfs(int u,int p){
        dep[u]=dep[p]+1;
        st[0][dfn[u]=++timestamp]=p;
        for(int &v:g[u]) if(v^p) dfs(v,u);
        R[u]=timestamp;
    }
    int lca(int x,int y){
        if(x==y) return x;
        if((x=dfn[x])>(y=dfn[y])) swap(x,y);
        int k=__lg(y-x++);
        return get(st[k][x],st[k][y-(1<<k)+1]);
    }
    void solve(){
        dfs(1,0);
        for(int j=1;j<=16;j++) for(int i=1;i+(1<<j)-1<=n;i++) st[j][i]=get(st[j-1][i],st[j-1][i+(1<<j-1)]);
        int Q;
        scanf("%d",&Q);
        int s,t,ox,oy,r;
        while(Q--){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox&&!oy) swap(s,t),swap(ox,oy);
            if(!ox&&!oy) printf("%d\n",s==t);
            else if(!ox) printf("1\n");
            else printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int SJQ;
    scanf("%d%d",&SJQ,&n);
    for(int i=1,a,b;i<n;i++) scanf("%d%d",&a,&b),deg[a]++,deg[b]++,g[a].push_back(b),g[b].push_back(a);
    if(SJQ==1) solve1::solve();
    else solve2::solve();
    return 0;
}