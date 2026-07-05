#include<bits/stdc++.h>
using namespace std;
#define maxn 100005
#define ll long long
#define frp freopen
#define fio(in,out) frp(in,"r",stdin),frp(out,"w",stdout)
void bug(){cout<<endl;}
template<typename T,typename ... Ts>
void bug(T x,Ts ... y){cout<<x<<" ",bug(y...);}
template<typename T=int>
T read(){
    T res=0,f=1;char c;
    for(;(c=getchar())<'0'||c>'9';c=='-'?f=-f:0);
    while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+c-'0',c=getchar();
    return res*f;
}
int n,m,C,rt=1e9,dep[maxn],dfn[maxn],ti,ed[maxn],f[maxn][20];
vector<int>g[maxn];
int upd(int x,int y){return dfn[x]<dfn[y]?x:y;}
int lca(int x,int y){
    if(x==y)return x;
    if((x=dfn[x])>(y=dfn[y]))swap(x,y);
    int s=__lg(y-x++);
    return upd(f[x][s],f[y-(1<<s)+1][s]);
}
int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)];}
int rnk(int x,int y){
    if(x==y)return 1;
    if(x==rt)return 2;
    if(y==rt)return 2;
    return 3;
}
void solve(){
    int i;
    for(i=1;i<=n;++i)if(g[i].size()>1)rt=i;
    m=read();
    for(i=1;i<=m;++i){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        set<int>x,y;
        if(s==t){
            puts(rnk(s,t)<=r?"1":"0");
            continue;
        }
        if(ox==0)x.insert(s);
        else x.insert(s),x.insert(rt),x.insert(t);
        if(oy==0)y.insert(t);
        else y.insert(s),y.insert(rt),y.insert(t);
        int ans=0;
        for(auto a:x)for(auto b:y)ans+=(rnk(a,b)<=r);
        printf("%d\n",ans);
    }
}
void solve2(){
    int i;
    m=read();
    for(i=1;i<=m;++i){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        if(s==t){
            puts("1");
            continue;
        }
        if(ox==0&&oy==0){
            puts("0");
            continue;
        }
        if(ox==0)puts("1");
        else if(oy==0)puts("1");
        else printf("%d\n",dis(s,t)+1);
    }
}
int mx[maxn],c[maxn],tr[maxn],ans[maxn],fat[maxn],sz[maxn];
struct ques{
    int u,r,i;
    bool operator<(const ques &b)const{
        return mx[u]>mx[b.u];
    }
};
vector<ques>p[maxn];
// vector<int>j[maxn];
// #define lbt(x) (x&-x)
// void add(int i,int x){for(;i<=n;i+=lbt(i))tr[i]+=x;}
// int ask(int i){int ans=0;for(;i;i-=lbt(i))ans+=tr[i];return ans;}
void dfs2(int u,int fa){
    mx[u]=0,fat[u]=fa,dfn[u]=++ti,sz[u]=1;
    for(int v:g[u])if(v!=fa)
        dfs2(v,u),mx[u]=max(mx[u],max(mx[v],v)),sz[u]+=sz[v];
        c[u]=mx[u]=sz[u];
    ed[u]=ti;
    // j[mx[u]].push_back(dfn[u]);
}
void solve3(){
    int i;
    m=read();
    for(i=1;i<=m;++i){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        p[s].push_back({t,r,i});
    }
    for(i=1;i<=n;++i)if(p[i].size()){
        memset(tr,0,sizeof(tr));
        ti=0;
        dfs2(i,0);
        sort(c+1,c+n+1);
        sort(p[i].begin(),p[i].end());
        // bug("!",mx[1999]);
        // int lst=mx[p[i].begin()->u];
        // if(i==1633)bug("!",c[n-265],mx[989]);
        if(i==11){
            // for(int j=1;j<=n;++j)bug("!",j,mx[j]);
        }
        for(auto q:p[i]){
            // if(lst!=mx[q.u])
            // {
            //     for(auto o:j[lst])add(o,1);    
            // }
            // lst=mx[q.u];
            // bug("!",i);
            int nw=q.u,k=n-(upper_bound(c+1,c+n+1,mx[q.u])-c-1);
            // bug("!",ed[q.u],dfn[q.u]);
            // k-=ask(ed[q.u])-ask(dfn[q.u]-1);
            // if(q.i==1999)bug("!",k);
            while(mx[nw]==mx[q.u])nw=fat[nw],++k;
            
            ans[q.i]=(k<=q.r);
            
        }
    }
    for(i=1;i<=m;++i)printf("%d\n",ans[i]);
}
void dfs1(int u,int fa){
    dep[u]=dep[fa]+1,f[dfn[u]=++ti][0]=fa;
    for(int v:g[u])if(v!=fa)
        dfs1(v,u);
}
int main(){
    int i,j,u,v;
    fio("industry.in","industry.out");
    C=read(),n=read();
    for(i=1;i<n;++i)u=read(),v=read(),g[u].push_back(v),g[v].push_back(u);
    dfs1(1,0);
    for(j=1;(1<<j)<=n;++j)for(i=1;i+(1<<j)-1<=n;++i)
        f[i][j]=upd(f[i][j-1],f[i+(1<<j-1)][j-1]);
    if(C==1){
        solve();
        return 0;
    }
    if(C==2){
        solve2();
        return 0;
    }
    solve3();
    return 0;
}