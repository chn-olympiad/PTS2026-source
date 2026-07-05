#include<iostream>
#include<vector>
#include<algorithm>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define dep(i,r,l) for(int i=r;i>=l;i--)
constexpr int N=2e3+5;
template<class T1,class T2>void cmax(T1&x,T2 y){
    x=x>y?x:y;
}
template<class T1,class T2>void cmin(T1&x,T2 y){
    x=x<y?x:y;
}
template<class T>T cabs(T x){
    return x>-x?x:-x;
}
int rd(){
    int x=0,f=1;
    char c=getchar();
    for(;!isdigit(c);c=getchar())f=c==45?-1:f;
    for(;isdigit(c);c=getchar())x=x*10+c-48;
    return x*f;
}
char obuf[23],top0;
void print(int x){
    if(!x)return putchar(48),void();
    if(x<0)x=-x,putchar(45);
    while(x)obuf[short(top0++)]=x%10+48,x/=10;
    while(top0)putchar(obuf[short(--top0)]);
}
using namespace std;
struct Data{
    int to,lim,id;
};
int sub,n,q,dep[N],dst[N],rk[N],kt[N];
vector<int>vec[N];
vector<Data>que[N];
int vis[N][N];
void dfs1(int u,int f){
    dst[u]=dep[u]=dep[f]+1;
    for(int v:vec[u]){
        if(v==f)continue;
        dfs1(v,u),cmax(dst[u],dst[v]);
    }
}
void dfs(int u,int f){
    if(f)vis[f][dst[u]-dep[u]+1]++;
    for(int v:vec[u]){
        if(v==f)continue;
        dfs(v,u);
        rep(i,1,n)vis[u][i]+=vis[v][i];
    }
}
int ans[N];
bool cmp(int x,int y){
    rep(i,1,n){
        if(vis[x][i]>vis[y][i])return 1;
        if(vis[x][i]<vis[y][i])return 0;
    }
    return 1;
}
bool comp(int x,int y){
    rep(i,1,n){
        if(vis[x][i]!=vis[y][i])return 0;
    }
    return 1;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    sub=rd(),n=rd();
    rep(i,2,n){
        int u=rd(),v=rd();
        vec[u].push_back(v);
        vec[v].push_back(u);
    }
    q=rd();
    rep(i,1,q){
        int u=rd(),v=rd(),p=rd(),q=rd(),lim=rd();
        que[u].push_back((Data){v,lim,i});
    }
    rep(i,1,n){
        if(que[i].empty())continue;
        rep(u,1,n){
            rep(v,1,n)vis[u][v]=0;
        }
        dfs(i,0);
        rep(i,1,n)rk[i]=i;
        sort(rk+1,rk+n+1,cmp);
        int pos=1;kt[rk[1]]=1;
        rep(i,2,n){
            if(comp(rk[i-1],rk[i])==0)kt[rk[i]]=++pos;
            else kt[rk[i]]=pos;
        }
        for(auto it:que[i]){
            int v=it.to,lim=it.lim,id=it.id;
            if(kt[v]<=lim)ans[id]=1;
            else ans[id]=0;
        }
    }
    rep(i,1,q)print(ans[i]),putchar(10);
    return 0;
}