#include <bits/stdc++.h>
using namespace std;
#define int long long
#define gc getchar_unlocked
#define pc putchar_unlocked
#define rep(i,b,e) for(int i=(b);i<=(e);i++)
#define lson l,m,p<<1
#define rson m+1,r,p<<1|1
#define rt 1,n,1
inline int in(){
    int v=0;bool f=0;char c=gc();
    while(!isdigit(c))f|=(c=='-'),c=gc();
    while(isdigit(c))v=v*10-'0'+c,c=gc();
    return f?-v:v;
}
inline void out(int x){
    if(x<0)pc('-'),x=-x;
    if(x<10)pc(x+'0');
    else out(x/10),pc(x%10+'0');
}
inline void vout(int x){
    out(x),pc('\n');
}
int c,n,cnt=0;
const int N=1e5+5;

struct sgtn{
    int v=0,as=-1;
    sgtn operator+(const sgtn&o)const{
    return {v+o.v,-1};}
}sgt[N<<2];
void pu(int l,int r,int p){if(l!=r)sgt[p]=sgt[p<<1]+sgt[p<<1|1];}
void pd(int l,int r,int p){
    if(l==r||sgt[p].as==-1)return;
    int k=sgt[p].as;sgt[p].as=-1;
    sgt[p<<1].as=sgt[p<<1|1].as=k;int m=(l+r)/2;
    sgt[p<<1].v=(m-l+1)*k,sgt[p<<1|1].v=(r-m)*k;
}
void assign(int s,int t,int v,int l,int r,int p){
    if(s<=l&&r<=t){sgt[p]={(r-l+1)*v,v};return;}
    int m=(l+r)/2;pd(l,r,p);
    if(s<=m)assign(s,t,v,lson);
    if(m<t)assign(s,t,v,rson);
    pu(l,r,p);
}
sgtn query(int s,int t,int l,int r,int p){
    if(s<=l&&r<=t)return sgt[p];
    sgtn ans;int m=(l+r)/2;pd(l,r,p);
    if(s<=m)ans=ans+query(s,t,lson);
    if(m<t)ans=ans+query(s,t,rson);
    pu(l,r,p);return ans;
}

struct node{
    int dep=0,dfn=0,fa=0,zsn=0,siz=0,top=0;
    vector<int>to;
}G[N];
void dfs1(int x){
    G[x].siz=1;int mx=0;
    for(auto s:G[x].to)
        if(s!=G[x].fa){
            G[s].dep=G[x].dep+1;G[s].fa=x;
            dfs1(s);G[x].siz+=G[s].siz;
            if(G[s].siz>mx)mx=G[s].siz,G[x].zsn=s;
        }
}
void dfs2(int x){
    G[x].dfn=++cnt;if(!G[x].top)G[x].top=x;
    if(G[x].zsn)G[G[x].zsn].top=G[x].top,dfs2(G[x].zsn);
    for(auto s:G[x].to)
        if(s!=G[x].fa&&s!=G[x].zsn)dfs2(s);
}
void assign(int x,int y,int v){
    while(G[x].top!=G[y].top){
        if(G[G[x].top].dep>G[G[y].top].dep)swap(x,y);
        assign(G[G[y].top].dfn,G[y].dfn,v,rt);
        y=G[G[y].top].fa;
    }
    if(G[x].dep>G[y].dep)swap(x,y);
    assign(G[x].dfn,G[y].dfn,v,rt);
}
int query(int x,int y){
    int ans=0;
    while(G[x].top!=G[y].top){
        if(G[G[x].top].dep>G[G[y].top].dep)swap(x,y);
        ans+=query(G[G[y].top].dfn,G[y].dfn,rt).v;y=G[G[y].top].fa;
    }
    if(G[x].dep>G[y].dep)swap(x,y);
    ans+=query(G[x].dfn,G[y].dfn,rt).v;
    return ans;
}
int dis(int x,int y,int ro){
    if(x==y)return 1;
    if(x==ro||y==ro)return 2;
    return 3;
}
signed main(){

    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    c=in(),n=in();
    rep(i,1,n-1){
        int x=in(),y=in();
        G[x].to.push_back(y);
        G[y].to.push_back(x);
    }
    dfs1(1);dfs2(1);


    if(c==1){
        int ro=0;
        rep(i,1,n)if(G[i].to.size()>1)ro=i;
        int m=in();
        while(m--){
            int s=in(),t=in(),ox=in(),oy=in(),r=in();
            int ans=0;
            int sx,sy;sx=s,sy=t;
            int tx=ox?t:s,ty=oy?s:t;
            if(ty==ro)swap(sy,ty);
            set<int>sp;sp.insert(tx),sp.insert(sx);if(sx!=tx)sp.insert(ro);
            set<int>se;se.insert(ty),se.insert(sy);if(ty!=sy)se.insert(ro);
            for(auto i:sp)
            for(auto j:se){
                ans+=dis(i,j,ro)<=r;
            }
            vout(ans);
        }
        return 0;
    }

    int m=in();
    while(m--){
        int s=in(),t=in(),ox=in(),oy=in(),r=in();
        if(c==2){
            assign(s,ox?t:s,1);vout(query(t,oy?s:t));
            assign(s,ox?t:s,0);
        }
        else vout(0);
    }

    return 0;
}
