#include<bits/stdc++.h>
using namespace std;
using llt=long long;
const llt N=100010;
struct GRAPH
{
    llt head[N],to[N<<1],nxt[N<<1],siz;
    void add(llt st,llt ed){to[++siz]=ed,nxt[siz]=head[st];head[st]=siz;}
}G;
llt id,n,m,deg[N],val[N],D[N],cur,dep[N],fa[N],tag[N];vector<llt> vec[N];
bool cmp(llt x,llt y){return vec[x]<vec[y];}
void bfs(llt rt)
{
    vector<llt> Q,tmp;cur=1;
    for(llt i=1;i<=n;i++) deg[i]=D[i];
    for(llt i=1;i<=n;i++) if(deg[i]==1&&i!=rt) Q.push_back(i),deg[i]=0,val[i]=1;
    for(llt k=1;k<=n;k++)
    {
        for(auto v:Q)
            for(llt i=G.head[v];i;i=G.nxt[i])
                if(deg[G.to[i]]){deg[G.to[i]]--;vec[G.to[i]].push_back(val[v]);if(deg[G.to[i]]==1&&G.to[i]!=rt) tmp.push_back(G.to[i]);}
        Q=tmp;tmp.clear();if(Q.size()==0) break;
        for(auto v:Q) sort(vec[v].begin(),vec[v].end()),reverse(vec[v].begin(),vec[v].end());
        sort(Q.begin(),Q.end(),cmp);
        val[Q[0]]=++cur;for(llt i=1;i<Q.size();i++) {if(vec[Q[i]]!=vec[Q[i-1]]) val[Q[i]]=++cur;else val[Q[i]]=cur;}
    }
    val[rt]=++cur;
}
void dfs(llt now,llt F)
{
    fa[now]=F,dep[now]=dep[F]+1;
    for(int i=G.head[now];i;i=G.nxt[i]) if(G.to[i]!=F) dfs(G.to[i],now);
}
llt find(llt x,llt y)
{
    llt res=dep[x]+dep[y];
    while(x!=y)
    {
        if(dep[x]<=dep[y]) y=fa[y];
        if(dep[y]<dep[x]) x=fa[x];
    }
    return res-dep[x]*2+1;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%lld%lld",&id,&n);
    for(llt i=1,u,v;i<n;i++) scanf("%lld%lld",&u,&v),G.add(u,v),G.add(v,u),D[u]++,D[v]++;
    if(id==2)
    {
        dfs(1,1);
        scanf("%lld",&m);for(llt i=1;i<=m;i++) 
        {
            llt s,t,ox,oy,r;
            scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
            if(ox&&oy) printf("%lld\n",find(s,t));
            else if(ox||oy) puts("1");
            else printf("%d\n",s==t);
        }
        return 0;
    }
    scanf("%lld",&m);for(llt i=1;i<=m;i++) 
    {
        llt s,t,ox,oy,r;
        scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
        bfs(s);
        for(llt i=1;i<=n;i++) if(val[i]>val[t]) r--;
        if(r>0) puts("1");else puts("0");
        cur=0;for(llt i=1;i<=n;i++) val[i]=0,vector<llt>().swap(vec[i]);
    }
    return 0;
}