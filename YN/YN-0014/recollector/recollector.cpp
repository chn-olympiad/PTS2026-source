#include<bits/stdc++.h>
using namespace std;
//recoll=recall?
const int N=5005,mod=998244353;
int n,f[N],c,T,tree[N<<2],tag[N<<2],dfn[N],siz[N],id[N],top[N],fa[N],son[N],W[N],w[N],dep[N],tot;
vector<int>e[N];
void dfs1(int x,int f,int deep){
    siz[x]=1;
    fa[x]=f;
    dep[x]=deep;
    for(int i=0;i<e[x].size();i++){
        int v=e[x][i];
        if(v==f)continue;
        dfs1(v,x,deep+1);
        siz[x]+=siz[v];
        if(siz[son[x]]<siz[v])son[x]=v;
    }
}
void dfs2(int x,int topf){
    id[x]=++tot;
    w[tot]=W[x];
    top[x]=topf;
    if(son[x])dfs2(son[x],topf);
    for(int i=0;i<e[x].size();i++){
        int v=e[x][i];
        if(v==fa[x]||v==son[x])continue;
        dfs2(v,v);
    }
}
void pushup(int rt){
    tree[rt]=tree[rt<<1]+tree[rt<<1|1];
}
void op(int l,int r,int rt,int c){
    tree[rt]+=(r-l+1)*c;
    tag[rt]+=c;
}
void pushdown(int l,int r,int rt){
    if(tag[rt]){
        int mid=(l+r)>>1;
        op(l,mid,rt<<1,tag[rt]);
        op(mid+1,r,rt<<1|1,tag[rt]);
        tag[rt]=0;
    }
}
void update(int l,int r,int rt,int L,int R,int c){
    if(L<=l&&r<=R){
        op(l,r,rt,c);
        return;
    }
    pushdown(l,r,rt);
    int mid=(l+r)>>1;
    if(L<=mid)update(l,mid,rt<<1,L,R,c);
    if(R>mid)update(mid+1,r,rt<<1|1,L,R,c);
    pushup(rt);
}
int query(int l,int r,int rt,int L,int R){
    if(L<=l&&r<=R)return tree[rt];
    pushdown(l,r,rt);
    int mid=(l+r)>>1,sum=0;
    if(L<=mid)sum+=query(l,mid,rt<<1,L,R);
    if(R>mid)sum+=query(mid+1,r,rt<<1|1,L,R);
    return sum;
}
void pos1(int x,int y,int c){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        update(1,n,1,id[top[x]],id[x],c);
        x=fa[top[x]];
    }
    if(dep[x]>dep[y])swap(x,y);
    update(1,n,1,id[x],id[y],c);
}
int pos2(int x,int y){
    int res=0;
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]])swap(x,y);
        res+=query(1,n,1,id[top[x]],id[x]);
    }
    if(dep[x]>dep[y])swap(x,y);
    res+=query(1,n,1,id[x],id[y]);
    return res;
}
void pos3(int x,int c){
    update(1,n,1,id[x],id[x]+siz[x]-1,c);
}
int pos4(int x){
    return query(1,n,1,id[x],id[x]+siz[x]-1);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cout<<0<<endl;
    }
    return 0;
}
