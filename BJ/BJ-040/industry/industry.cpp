#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m;
vector<int>e[N];
namespace Sub1 {
int rt;
int f(int x,int y) {
    if(x==rt) {
        if(y==rt)return 1;
        else return 2;
    } else {
        if(y==x)return 1;
        else if(y==rt)return 2;
        else return 3;
    }
}
void solve() {
    for(int i=1;i<=n;i++)
        if(e[i].size()==n-1)rt=i;
    while(m--) {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        int res=0;
        vector<int>v1,v2;
        if(ox==0&&oy==0) {
            v1.push_back(s);
            v2.push_back(t);
        } else if(ox==0&&oy==1) {
            v1.push_back(s);
            if(s==t)v2.push_back(t);
            else if(s==rt||t==rt)v2.push_back(s),v2.push_back(t);
            else v2.push_back(s),v2.push_back(t),v2.push_back(rt);
        } else if(ox==1&&oy==0) {
            v2.push_back(t);
            if(s==t)v1.push_back(s);
            else if(s==rt||t==rt)v1.push_back(s),v1.push_back(t);
            else v1.push_back(s),v1.push_back(t),v1.push_back(rt);
        } else if(ox==1&&oy==1) {
            if(s==t)v1.push_back(s);
            else if(s==rt||t==rt)v1.push_back(s),v1.push_back(t);
            else v1.push_back(s),v1.push_back(t),v1.push_back(rt);
            if(s==t)v2.push_back(t);
            else if(s==rt||t==rt)v2.push_back(s),v2.push_back(t);
            else v2.push_back(s),v2.push_back(t),v2.push_back(rt);
        }
        for(auto u:v1)
            for(auto v:v2)
                res+=(f(u,v)<=r);
        printf("%d\n",res);
    }

}
}

namespace Sub2 {

int fa[N],id[N],top[N],dep[N],son[N],siz[N],tot;

struct SegmentTree {
    int L[N<<2],R[N<<2],lz[N<<2],sum[N<<2];
    #define ls ((p)<<1)
    #define rs ((p)<<1|1)
    void pushup(int p) {
        sum[p]=sum[ls]+sum[rs];
    }
    void build(int p,int l,int r) {
        L[p]=l,R[p]=r;
        if(l==r)return sum[p]=0,void();
        int mid=l+r>>1;
        build(ls,l,mid);
        build(rs,mid+1,r);
        pushup(p);
    }
    void pushlz(int p,int d) {
        lz[p]+=d,sum[p]+=(R[p]-L[p]+1)*d;
    }
    void pushdown(int p) {
        pushlz(ls,lz[p]);pushlz(rs,lz[p]);
        lz[p]=0;
    }
    void update(int p,int l,int r,int d) {
        if(L[p]>=l&&R[p]<=r)return pushlz(p,d);
        int mid=L[p]+R[p]>>1;
        pushdown(p);
        if(l<=mid)update(ls,l,r,d);
        if(r>mid)update(rs,l,r,d);
        pushup(p);
    }
    int query(int p,int l,int r) {
        if(L[p]>=l&&R[p]<=r)return sum[p];
        int mid=L[p]+R[p]>>1,res=0;
        pushdown(p);
        if(l<=mid)res+=query(ls,l,r);
        if(r>mid)res+=query(rs,l,r);
        return res;
    }
}tree;
void dfs1(int x,int f,int d) {
    fa[x]=f,siz[x]=1,dep[x]=d;
    for(auto v:e[x]) {
        if(v==f)continue;
        dfs1(v,x,d+1);
        siz[x]+=siz[v];
        if(siz[v]>siz[son[x]])son[x]=v;
    }
}
void dfs2(int x,int tp) {
    id[x]=++tot,top[x]=tp;
    if(!son[x])return;
    dfs2(son[x],tp);
    for(auto v:e[x]) {
        if(v==son[x]||v==fa[x])continue;
        dfs2(v,v);
    }
}
void Update(int x,int y,int d) {
    while(top[x]!=top[y]) {
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        tree.update(1,id[top[x]],id[x],d);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    tree.update(1,id[x],id[y],d);
}
int Query(int x,int y) {
    int res=0;
    while(top[x]!=top[y]) {
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        res+=tree.query(1,id[top[x]],id[x]);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    res+=tree.query(1,id[x],id[y]);
    return res;
}
void solve() {
    tree.build(1,1,n);
    dfs1(1,1,1);
    dfs2(1,1);
    while(m--) {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(ox==0)Update(s,s,1);
        else Update(s,t,1);
        if(oy==0)printf("%d\n",Query(t,t));
        else printf("%d\n",Query(s,t));
        if(ox==0)Update(s,s,-1);
        else Update(s,t,-1);
    }
}
}
namespace Sub4 {

struct Node {
    int rk,fa;
    vector<string>v;
    string s;
}a[15][15];
void dfs(int rt,int x,int f) {
    a[rt][x].fa=f;//a[rt][x].id=x;
    for(auto v:e[x]) {
        if(v==f)continue;
        dfs(rt,v,x);
    }
    sort(a[rt][x].v.begin(),a[rt][x].v.end());
    reverse(a[rt][x].v.begin(),a[rt][x].v.end());
    a[rt][x].s="1";
    for(auto str:a[rt][x].v)a[rt][x].s+=str;
    a[rt][x].s+="0";
    int tmp=x;
    while(tmp!=rt) {
        tmp=a[rt][tmp].fa;
        a[rt][tmp].v.push_back(a[rt][x].s);
    }
}

void solve() {
    for(int i=1;i<=n;i++)
        dfs(i,i,i);
    //for(int i=1;i<=n;i++)
        //cout<<i<<" "<<a[1][i].s<<'\n';
    for(int i=1;i<=n;i++) {
        for(int j=1;j<=n;j++) {
            a[i][j].rk=1;
            for(int k=1;k<=n;k++) {
                if(a[i][j].s<a[i][k].s)
                    a[i][j].rk++;
            }
        }
    }
    while(m--) {
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(a[s][t].rk<=r)printf("1\n");
        else printf("0\n");
    }
}
}
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=1,u,v;i<n;i++) {
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    scanf("%d",&m);
    if(c==1)Sub1::solve();
    if(c==2)Sub2::solve();
    if(c==5||c==6)Sub4::solve();
    return 0;
}
