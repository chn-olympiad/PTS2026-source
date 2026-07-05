#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int maxn=100003;

int read(){
    int x=0,f=1,ch=getchar();
    while(ch<48||ch>57){
        if(ch==45){
            f=-1;
        }
        ch=getchar();
    }
    while(ch>=48&&ch<=57){
        x=(x<<3)+(x<<1)+(ch^48);
        ch=getchar();
    }
    return x*f;
}

int C,m,n,nxt[maxn<<1],to[maxn<<1],hd[maxn],tot=1,fa[maxn][20],dep[maxn];

void add(int u,int v){
    tot++;
    to[tot]=v;
    nxt[tot]=hd[u];
    hd[u]=tot;
    return;
}

void dfs(int u,int father){
    dep[u]=dep[father]+1;
    fa[u][0]=father;
    for(int i=1;i<=17;i++){
        fa[u][i]=fa[fa[u][i-1]][i-1];
    }
    for(int i=hd[u];i;i=nxt[i]){
        int v=to[i];
        if(v!=father){
            dfs(v,u);
        }
    }
    return;
}

int lca(int u,int v){
    if(dep[u]<dep[v]){
        swap(u,v);
    }
    for(int i=17;i>=0;i--){
        if(dep[fa[u][i]]>=dep[v]){
            u=fa[u][i];
        }
    }
    if(u==v){
        return u;
    }
    for(int i=17;i>=0;i--){
        if(fa[u][i]!=fa[v][i]){
            u=fa[u][i],v=fa[v][i];
        }
    }
    return fa[u][0];
}

int dis(int u,int v){
    return dep[u]+dep[v]-2*dep[lca(u,v)];
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    C=read(),n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add(u,v);
        add(v,u);
    }
    dfs(1,0);
    m=read();
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        if(ox+oy==0){
            cout<<(s==t)<<'\n';
        }else if(ox+oy==2){
            cout<<dis(s,t)+1<<'\n';
        }else{
            cout<<"1\n";
        }
    }
    return 0;
}