#include <bits/stdc++.h>    
using namespace std;        
#define ll long long        
inline int read(){      
    int d=0,f=0;char ch=getchar();      
    while (!isdigit(ch)) f|=(ch=='-'),ch=getchar();     
    while (isdigit(ch)) d=d*10+ch-'0',ch=getchar();     
    return f?-d:d;      
}       
const int N=100005;     
int n,m,dg[N],e[N<<1],ne[N<<1],h[N],idx=1;
inline void add_e(int a,int b) {e[idx]=b,ne[idx]=h[a],h[a]=idx++;}
inline void solve1(){
    n=read();int rt=0;
    for (int i=1;i<n;i++) dg[read()]++,dg[read()]++;
    for (int i=1;i<=n;i++) if (dg[rt]<dg[i]) rt=i;
    m=read();
    for (int i=1;i<=m;i++){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        if (s==t) printf("1\n");
        else if (ox==0&&oy==0){
            if (s==rt||t==rt) printf("%d\n",r>=2);
            else printf("%d\n",r>=3);
        }
        else if (ox==0||oy==0){
            if (s==rt||t==rt) printf("%d\n",(r>=1)+(r>=2));
            else printf("%d\n",(r>=1)+(r>=2)+(r>=3));
        }
        else{
            if (s==rt||t==rt) printf("%d\n",2*((r>=1)+(r>=2))); 
            else printf("%d\n",3*(r>=1)+4*(r>=2)+2*(r>=3));
        }
    }
}
int dep[N],fa[N],top[N],son[N],sz[N];
void dfs1(int u){
    sz[u]=1;
    for (int i=h[u];i;i=ne[i]){
        int v=e[i];
        if (v^fa[u]){
            fa[v]=u,dep[v]=dep[u]+1;
            dfs1(v),sz[u]+=sz[v];
            if (sz[son[u]]<sz[v]) son[u]=v;
        }
    }
}
void dfs2(int u,int tp){
    top[u]=tp;
    if (son[u]) dfs2(son[u],tp);
    for (int i=h[u];i;i=ne[i]){
        int v=e[i];
        if (v^fa[u]&&v^son[u]) dfs2(v,v);
    }
}
inline int LCA(int x,int y) {
    while (top[x]^top[y]) {
        if (dep[top[x]]<dep[top[y]]) swap(x,y);
        x=fa[top[x]];
    }
    return dep[x]<dep[y]?x:y;
}
inline int dis(int x,int y) {
    int lca=LCA(x,y);
    return dep[x]+dep[y]-dep[lca]*2;
}
inline void solve2(){
    n=read();
    for (int i=1;i<n;i++) {
        int u=read(),v=read();
        add_e(u,v),add_e(v,u);
    }
    dfs1(1),dfs2(1,1);m=read();
    for (int i=1;i<=m;i++){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        if (s==t) printf("1\n");
        else if (ox==0&&oy==0) printf("0\n");
        else if (ox==0) printf("1\n");
        else if (oy==0) printf("1\n");
        else printf("%d\n",dis(s,t)+1); 
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c=read();
    if (c==1) {solve1();return 0;}
    if (c==2) {solve2();return 0;}
    return 0;   
}

/*
g++ industry.cpp -o industry -O2 -std=c++14 -Wno-unused-result

*/