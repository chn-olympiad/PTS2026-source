#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
#include<queue>
using namespace std;
const int N=200010,M=6000000,Q=100000,K=20;
struct bit
{
    int val[N];
    void add(int p,int x)
    {
        int i;
        for (i=p;i<N;i+=i&-i) val[i]+=x;
    }
    int ask(int p)
    {
        int x,i;
        x=0;
        for (i=p;i;i-=i&-i) x+=val[i];
        return x;
    }
}bit1;
int n,head[N],nxt[N],tot,to[N],d[N],rt[N],id[N],t,l[N],r[N],id2[Q],ooyy[Q],rr[Q],a[N],g[K][N],p[N];
long long val[N],ans[Q];
vector<pair<int,int> >id1[N],id3[N];
vector<int>id4;
struct sgt
{
    long long val[M];
    int rs[M],ls[M],m=0;
    bool ask(int x,int y,int l,int r)
    {
        int mid;
        if (l==r) return val[x]>val[y];
        mid=l+r>>1;
        if (val[rs[x]]==val[rs[y]]) return ask(ls[x],ls[y],l,mid);
        return ask(rs[x],rs[y],mid+1,r);
    }
    int modify(int x,int l,int r,int p,long long y)
    {
        int z,mid;
        z=++m;
        val[z]=val[x]+y;
        ls[z]=ls[x];
        rs[z]=rs[x];
        if (l==r) return z;
        mid=l+r>>1;
        if (p<=mid) ls[z]=modify(ls[z],l,mid,p,y);
        else rs[z]=modify(rs[z],mid+1,r,p,y);
        return z;
    }
}sgt1;
struct edge
{
    int id;
    friend bool operator > (edge x,edge y)
    {
        return sgt1.ask(rt[x.id],rt[y.id],1,n*2);
    }
};
priority_queue<edge,vector<edge>,greater<edge> >q;
void add(int u,int v)
{
    nxt[tot]=head[u];
    to[tot]=v;
    head[u]=tot++;
    d[u]++;
}
int rand2()
{
    return rand()&32767;
}
long long rand1()
{
    return (long long)rand2()<<30^rand2()<<15^rand2();
}
void dfs(int u,int f)
{
    int i,v;
    g[0][u]=f;
    d[u]=d[f]+1;
    l[u]=t++;
    for (i=head[u];i>=0;i=nxt[i])
    {
        v=to[i];
        if (v==f) continue;
        dfs(v,u);
    }
    r[u]=t;
}
int lca(int u,int v)
{
    int i;
    if (d[u]>d[v]) swap(u,v);
    for (i=K-1;i>=0;i--) if (d[u]<=d[g[i][v]]) v=g[i][v];
    for (i=K-1;i>=0;i--) if (g[i][u]!=g[i][v])
    {
        u=g[i][u];
        v=g[i][v];
    }
    if (u!=v) u=g[0][u];
    return u;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,i,u,v,last,m,x,rt1,j,ooxx,siz,k;
    edge edge1;
    scanf("%d%d",&c,&n);
    for (i=1;i<=n;i++) head[i]=-1;
    for (i=0;i<n-1;i++)
    {
        scanf("%d%d",&u,&v);
        add(u,v);
        add(v,u);
    }
    for (i=1;i<=n*2;i++) val[i]=rand1();
    for (i=1;i<=n;i++) if (d[i]==1)
    {
        edge1.id=head[i];
        q.push(edge1);
    }
    last=0;
    for (m=1;!q.empty();)
    {
        x=q.top().id;
        q.pop();
        if (sgt1.val[last]!=sgt1.val[rt[x]]) m++;
        last=rt[x];
        id[x]=m;
        u=to[x];
        if (--d[u]==1)
        {
            for (i=head[u];id[i^1];i=nxt[i]);
            x=i;
            for (i=head[u];i>-1;i=nxt[i]) if (i!=x) rt[x]=sgt1.modify(rt[x],1,n*2,id[i^1],val[id[i^1]]);
            edge1.id=x;
            q.push(edge1);
        }
        else if (!d[u])
        {
            rt1=sgt1.modify(rt[x^1],1,n*2,id[x],val[id[x]]);
            for (i=head[u];i>-1;i=nxt[i]) if (i!=(x^1))
            {
                rt[i]=sgt1.modify(rt1,1,n*2,id[i^1],-val[id[i^1]]);
                edge1.id=i;
                q.push(edge1);
            }
        }
    }
    for (i=0;i<tot;i++) id[i]=n*2-id[i];
    dfs(1,0);
    for (i=1;i<K;i++) for (j=1;j<=n;j++) g[i][j]=g[i-1][g[i-1][j]];
    for (i=1;i<=n;i++) p[l[i]]=i;
    for (i=1;i<=n;i++)
    {
        id1[l[i]].push_back(make_pair(i,1));
        for (j=head[i];j>=0;j=nxt[j])
        {
            u=to[j];
            if (l[u]<l[i])
            {
                id1[0].push_back(make_pair(i,id[j]));
                id1[r[i]].push_back(make_pair(i,id[j]));
            }
            else id1[l[u]].push_back(make_pair(i,id[j]));
        }
    }
    scanf("%d",&m);
    for (i=0;i<m;i++)
    {
        scanf("%d%d%d%d%d",&u,&id2[i],&ooxx,&ooyy[i],&rr[i]);
        if (rr[i]==1)
        {
            if (!(ooxx||ooyy[i]))
            {
                if (u==id2[i]) ans[i]=1;
            }
            else if (!(ooxx&&ooyy[i])) ans[i]=1;
            else ans[i]=d[u]+d[id2[i]]-d[lca(u,id2[i])]*2+1;
            continue;
        }
        if (!ooxx) id3[l[u]].push_back(make_pair(i,id2[i]));
        else if (ooyy[i])
        {
            ooyy[i]=0;
            id4.clear();
            v=lca(u,id2[i]);
            for (j=u;j!=v;j=g[0][j]) id4.push_back(j);
            for (j=id2[i];j!=v;j=g[0][j]) id4.push_back(j);
            id4.push_back(v);
            siz=id4.size();
            for (j=0;j<siz;j++) for (k=0;k<siz;k++) id3[l[id4[j]]].push_back(make_pair(i,id4[k]));
        }
        else
        {
            id4.clear();
            v=lca(u,id2[i]);
            for (j=u;j!=v;j=g[0][j]) id4.push_back(j);
            for (j=id2[i];j!=v;j=g[0][j]) id4.push_back(j);
            id4.push_back(v);
            siz=id4.size();
            for (j=0;j<siz;j++) id3[l[id4[j]]].push_back(make_pair(i,id2[i]));
        }
    }
    for (i=1;i<=n;i++) a[i]=1;
    for (i=1;i<=n;i++) bit1.add(a[i],1);
    for (i=0;i<n;i++)
    {
        siz=id1[i].size();
        for (j=0;j<siz;j++)
        {
            u=id1[i][j].first;
            bit1.add(a[u],-1);
            a[u]=id1[i][j].second;
            bit1.add(a[u],1);
        }
        siz=id3[i].size();
        for (j=0;j<siz;j++)
        {
            x=id3[i][j].first;
            id2[x]=id3[i][j].second;
            if (!ooyy[x])
            {
                if (bit1.ask(a[id2[x]]-1)+1<=rr[x]) ans[x]++;
            }
            else
            {
                u=lca(p[i],id2[x]);
                if (bit1.ask(a[u]-1)+1<=rr[x])
                {
                    v=id2[x];
                    for (k=K-1;k>=0;k--) if (d[g[k][v]]>=d[u]&&bit1.ask(a[g[k][v]]-1)+1>rr[x]) v=g[k][v];
                    if (bit1.ask(a[v]-1)+1>rr[x]) v=g[0][v];
                    ans[x]+=d[p[i]]+d[v]-d[u]*2+1;
                }
                else
                {
                    v=p[i];
                    for (k=K-1;k>=0;k--) if (g[k][v]&&bit1.ask(a[g[k][v]]-1)+1<=rr[x]) v=g[k][v];
                    ans[x]+=d[p[i]]-d[v]+1;
                }
            }
        }
    }
    for (i=0;i<m;i++) printf("%lld\n",ans[i]);
    return 0;
}
/*
0
6
4 2
6 3
3 4
5 1
1 3
1
2 1 0 0 5
*/