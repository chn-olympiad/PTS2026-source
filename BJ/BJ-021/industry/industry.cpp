#include<bits/stdc++.h>
#define up(i,l,r) for(int i=(l);i<=(r);++i)
#define down(i,l,r) for(int i=(l);i>=(r);--i)
#define pi pair<int,int>
#define p1 first
#define p2 second
#define m_p make_pair
#define pb push_back
#define eb emplace_back
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0;short t=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')t=-1;ch=getchar();}
    while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*t;
}
int n,q;
namespace sub1{
    const int maxn=1e5+10;
    int deg[maxn];
    void slv(){
        n=read();
        up(i,1,n-1){
            int x=read(),y=read();
            ++deg[x],++deg[y];
        }int rt=0;up(i,1,n)if(deg[i]==n-1)rt=i;
        q=read();
        auto rk=[&](int x,int y){
            if(x==y)return 1;
            if(x==rt)return 2;
            else if(y==rt)return 2;
            else return 3;
        };
        auto chain=[&](int x,int y,int o){
            vector<int>v;v.eb(x);
            if(!o)return v;
            if(x!=y){
                if(x==rt)v.eb(y);
                else if(y==rt)v.eb(y);
                else v.eb(rt),v.eb(y);
            }
            return v;
        };
        while(q--){
            int x=read(),y=read(),o1=read(),o2=read(),r=read();
            auto A=chain(x,y,o1),B=chain(y,x,o2);
            int res=0;
            for(int p:A)for(int q:B)if(rk(p,q)<=r)res++;
            printf("%d\n",res);
        }
    }
}
namespace sub2{
    const int maxn=1e5+10;
    vector<int>E[maxn];
    int dep[maxn];
    int fa[maxn][20];
    void dfs(int u,int fa){
        dep[u]=dep[fa]+1;sub2::fa[u][0]=fa;
        for(int x:E[u])if(x!=fa)dfs(x,u);
    }
    int lca(int x,int y){
        if(dep[x]>dep[y])swap(x,y);
        down(i,19,0)if(dep[fa[y][i]]>=dep[x])y=fa[y][i];
        if(x==y)return x;
        down(i,19,0)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
        return fa[x][0];
    }
    int dis(int x,int y){
        return dep[x]+dep[y]-dep[lca(x,y)]*2+1;
    }
    void slv(){
        n=read();
        up(i,1,n-1){
            int x=read(),y=read();
            E[x].eb(y),E[y].eb(x);
        }
        dfs(1,0);up(i,1,19)up(j,1,n)fa[j][i]=fa[fa[j][i-1]][i-1];
        q=read();
        while(q--){
            int x=read(),y=read(),o1=read(),o2=read(),r=read();
            int res=0;
            if(!o1){if(!o2)res=x==y;else res=1;}
            else{if(!o2)res=1;else res=dis(x,y);}
            printf("%d\n",res);
        }
    }
}
namespace sub3{
    const int maxn=1e5+10;
    const int P1=998244353,P2=1e9+7;
    const int x=23333,y=19260817;
    int rk[maxn],h1[maxn],h2[maxn],trk[maxn],tfa[maxn],fa[maxn];
    vector<int>E[maxn];
    void dfs(int u){
        h1[u]=h2[u]=1;
        for(int x:E[u])if(x!=fa[u]){
            fa[x]=u;dfs(x);h1[u]=h1[u]*1llu*(h1[x]+y)%P1,h2[u]=h2[u]*1llu*(h2[x]+y)%P2;
        }
        h1[u]=(h1[u]+x)%P1;
        h2[u]=(h2[u]+x)%P2;
    }
    struct node{
        int x;
        node(int _x){x=_x;}
    };
    bool operator<(node a,node b){
        vector<int>s1,s2;
        for(int p:E[a.x])if(p!=fa[a.x])s1.eb(rk[p]);
        for(int p:E[b.x])if(p!=fa[b.x])s2.eb(rk[p]);
        sort(s1.begin(),s1.end(),greater<int>());
        sort(s2.begin(),s2.end(),greater<int>());
        return s1>s2;
    }
    int cnt[maxn];
    void work(int u){
        priority_queue<node>Q;up(i,1,n)if(E[i].size()==1&&i!=u)Q.push(node(i));fa[u]=0,dfs(u);
        up(i,1,n)cnt[i]=E[i].size()-(i!=u);
        int la=0,c=0;
        while(!Q.empty()){
            int u=Q.top().x;Q.pop();
            if((!la)||h1[u]!=h1[la]||h2[u]!=h2[la])rk[u]=++c;
            else rk[u]=c;la=u;
            if(!(--cnt[fa[u]]))Q.push(node(fa[u]));
        }
    }
    void slv(){
        n=read();
        up(i,1,n-1){
            int x=read(),y=read();
            E[x].eb(y),E[y].eb(x);
        }
        q=read();
        while(q--){
            int x=read(),y=read(),o1=read(),o2=read(),r=read();
            work(x);int res=1;up(i,1,n)if(rk[i]>rk[y])res++;res=res<=r;printf("%d\n",res);
        }
    }
}
void slv(){
    int c=read();
    if(c==1)sub1::slv();
    else if(c==2)sub2::slv();
    else sub3::slv();
}
int main(){
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    slv();
    return 0;
}