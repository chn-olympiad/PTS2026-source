#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,m,cnt,head[N];
int nxt[N],to[N],rd[N];
int c,f[N][21],dep[N];
void add(int u,int v){
    to[++cnt]=v;
    nxt[cnt]=head[u];
    head[u]=cnt;
    rd[v]++;
}
void dfs(int u,int pre){
    f[u][0]=pre;
    dep[u]=dep[pre]+1;
    for(int k=1;k<=20;k++)
    f[u][k]=f[f[u][k-1]][k-1];
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v==pre)continue;
        dfs(v,u);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    if(x==y)return x;
    for(int k=20;k>=0;k--)
    if(dep[f[x][k]]>=dep[y]){
        x=f[x][k];
        if(x==y)return x;
        if(dep[x]==dep[y])break;
    }
    for(int k=20;k>=0;k--)
    if(f[x][k]!=f[y][k]){
        x=f[x][k];
        y=f[y][k];
    }
    return f[x][0];
}
int read(){
    int x=0;char c=getchar();
    while(c<'0'||c>'9')c=getchar();
    while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar();
    return x;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read();n=read();
    int rt=0;
    for(int i=1;i<n;i++){
        int u=read();
        int v=read();
        add(u,v);add(v,u);
    }
    for(int i=1;i<=n;i++)
    if(rd[i]==n-1)rt=i;
    dfs(1,0);m=read();
    while(m--){
        int u=read();
        int v=read();
        int px=read();
        int py=read();
        int rk=read();
        if(rk==1){
            if(px==0&&py==0)
            printf("%d\n",(u==v));
            else if(px&&py)
            printf("%d\n",dep[u]+dep[v]-2*dep[lca(u,v)]+1);
            else printf("1\n");
            continue;
        }
        if(rt){
            if(u==v){
                printf("%d\n",1);
                continue;
            }
            if(u==rt||v==rt){
                if(px==0&&py==0)
                printf("%d\n",(rk>=2));
                else if(px&&py)
                printf("%d\n",(rk==1?2:4));
                else printf("%d\n",(rk==1?1:2));
                continue;
            }
            if(px==0&&py==0)
            printf("%d\n",(rk>=3));
            else if(px&&py)
            printf("%d\n",(rk==1?3:(rk==2?7:(rk>=3?9:0))));
            else printf("%d\n",(rk<=3?rk:3));
        }
    }
    return 0;
}
